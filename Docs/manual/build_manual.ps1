# Build the O2EM-NG user manual (DOCX + PDF) from Docs/manual/content.txt.
# Requires Microsoft Word (COM). The emulator sources and owner-supplied
# original images are not modified. Only processed copies under Docs/manual
# are written.
#
# Usage:
#   powershell -NoProfile -ExecutionPolicy Bypass -File Docs/manual/build_manual.ps1

param(
    [string]$Root = "D:\Project\O2EM-NG",
    [string]$OutPdf = "D:\Project\O2EM-NG\Docs\O2EM-NG_User_Manual.pdf"
)

$ErrorActionPreference = 'Stop'
$manualDir = Join-Path $Root 'Docs\manual'
$contentPath = Join-Path $manualDir 'content.txt'
$docxPath = Join-Path $manualDir 'O2EM-NG_User_Manual.docx'

if (-not (Test-Path $contentPath)) { throw "Missing content: $contentPath" }

# Word colours are BGR integers.
function C([int]$r, [int]$g, [int]$b) { return (($b -shl 16) -bor ($g -shl 8) -bor $r) }

$navy    = C 20 40 75
$red     = C 181 31 36
$gold    = C 200 162 74
$ink     = C 31 31 31
$gray    = C 90 90 90
$light   = C 246 247 249
$rule    = C 200 204 210
$noteBg  = C 235 241 250
$tipBg   = C 235 247 238
$warnBg  = C 253 243 232
$quoteBg = C 244 245 247

$word = New-Object -ComObject Word.Application
$word.Visible = $false
$word.DisplayAlerts = 0
$word.AutomationSecurity = 3

try {
    $doc = $word.Documents.Add()
    $doc.PageSetup.PageWidth = $word.CentimetersToPoints(21.0)
    $doc.PageSetup.PageHeight = $word.CentimetersToPoints(29.7)
    $doc.PageSetup.TopMargin = $word.CentimetersToPoints(2.1)
    $doc.PageSetup.BottomMargin = $word.CentimetersToPoints(1.9)
    $doc.PageSetup.LeftMargin = $word.CentimetersToPoints(2.2)
    $doc.PageSetup.RightMargin = $word.CentimetersToPoints(2.2)
    $doc.PageSetup.HeaderDistance = $word.CentimetersToPoints(1.0)
    $doc.PageSetup.FooterDistance = $word.CentimetersToPoints(0.9)
    $doc.Sections.Item(1).PageSetup.DifferentFirstPageHeaderFooter = $true

    # ------------------------------------------------------------- styles
    $normal = $doc.Styles.Item(-1)
    $normal.Font.Name = "Segoe UI"
    $normal.Font.Size = 10
    $normal.Font.Color = $ink
    $normal.ParagraphFormat.SpaceBefore = 0
    $normal.ParagraphFormat.SpaceAfter = 5
    $normal.ParagraphFormat.LineSpacingRule = 0

    $h1 = $doc.Styles.Item(-2)
    $h1.Font.Name = "Segoe UI"
    $h1.Font.Size = 20
    $h1.Font.Bold = $true
    $h1.Font.Italic = $false
    $h1.Font.Color = $navy
    $h1.ParagraphFormat.PageBreakBefore = $true
    $h1.ParagraphFormat.SpaceBefore = 0
    $h1.ParagraphFormat.SpaceAfter = 11
    $h1.ParagraphFormat.KeepWithNext = $true
    $h1b = $h1.ParagraphFormat.Borders.Item(-3)
    $h1b.LineStyle = 1
    $h1b.LineWidth = 12
    $h1b.Color = $red

    $h2 = $doc.Styles.Item(-3)
    $h2.Font.Name = "Segoe UI"
    $h2.Font.Size = 13
    $h2.Font.Bold = $true
    $h2.Font.Italic = $false
    $h2.Font.Color = $navy
    $h2.ParagraphFormat.SpaceBefore = 12
    $h2.ParagraphFormat.SpaceAfter = 4
    $h2.ParagraphFormat.KeepWithNext = $true

    function Add-Para([string]$text) {
        $p = $doc.Paragraphs.Add()
        if ($text -ne '') { $p.Range.InsertBefore($text) }
        return $p
    }

    function Add-Spacer([double]$points = 6) {
        $p = $doc.Paragraphs.Add()
        $p.Range.Font.Size = 2
        $p.Range.ParagraphFormat.SpaceAfter = $points
        $p.Range.ParagraphFormat.SpaceBefore = 0
        return $p
    }

    function Add-Table([string[]]$head, $rows) {
        if ($null -eq $head -or $head.Count -eq 0) { return }
        $cols = $head.Count
        $body = @($rows)
        $p = $doc.Paragraphs.Add()
        $t = $doc.Tables.Add($p.Range, ($body.Count + 1), $cols)
        $t.Range.Font.Name = "Segoe UI"
        $t.Range.Font.Size = 9
        $t.Range.Font.Color = $ink
        $t.Range.ParagraphFormat.SpaceBefore = 2
        $t.Range.ParagraphFormat.SpaceAfter = 2
        $t.Range.ParagraphFormat.LineSpacingRule = 0

        for ($c = 0; $c -lt $cols; $c++) {
            $cell = $t.Cell(1, $c + 1)
            $cell.Range.Text = $head[$c]
            $cell.Range.Font.Bold = $true
            $cell.Range.Font.Color = (C 255 255 255)
            $cell.Shading.BackgroundPatternColor = $navy
            $cell.VerticalAlignment = 1
        }
        for ($r = 0; $r -lt $body.Count; $r++) {
            $rowData = @($body[$r])
            for ($c = 0; $c -lt $cols; $c++) {
                $val = if ($c -lt $rowData.Count) { [string]$rowData[$c] } else { '' }
                if ($val -ne '') { $t.Cell($r + 2, $c + 1).Range.Text = $val }
                if (($r % 2) -eq 1) {
                    $t.Cell($r + 2, $c + 1).Shading.BackgroundPatternColor = $light
                }
            }
        }

        $t.Borders.InsideLineStyle = 1
        $t.Borders.OutsideLineStyle = 1
        $t.Borders.InsideLineWidth = 4
        $t.Borders.OutsideLineWidth = 4
        $t.Borders.InsideColor = $rule
        $t.Borders.OutsideColor = $rule
        $t.Rows.Item(1).HeadingFormat = $true
        for ($r = 1; $r -le $t.Rows.Count; $r++) {
            $t.Rows.Item($r).AllowBreakAcrossPages = $false
        }

        # Allocate width in proportion to the longest cell in each column.
        $weights = @()
        for ($c = 0; $c -lt $cols; $c++) {
            $max = $head[$c].Length
            foreach ($rd in $body) {
                $a = @($rd)
                if ($c -lt $a.Count) { $max = [Math]::Max($max, ([string]$a[$c]).Length) }
            }
            $weights += [Math]::Max(9, [Math]::Min(55, $max))
        }
        $total = ($weights | Measure-Object -Sum).Sum
        $t.PreferredWidthType = 3
        $t.PreferredWidth = $word.CentimetersToPoints(16.6)
        for ($c = 0; $c -lt $cols; $c++) {
            $cm = 16.6 * $weights[$c] / $total
            $col = $t.Columns.Item($c + 1)
            $col.PreferredWidthType = 3
            $col.PreferredWidth = $word.CentimetersToPoints($cm)
        }
        Add-Spacer 5 | Out-Null
    }

    function Add-Callout([string]$label, [string]$text, [int]$bg, [int]$bar) {
        $p = $doc.Paragraphs.Add()
        $t = $doc.Tables.Add($p.Range, 1, 1)
        $t.PreferredWidthType = 3
        $t.PreferredWidth = $word.CentimetersToPoints(16.2)
        $t.Borders.Enable = $false
        $cell = $t.Cell(1, 1)
        $cell.Shading.BackgroundPatternColor = $bg
        $barBorder = $cell.Borders.Item(-2)
        $barBorder.LineStyle = 1
        $barBorder.LineWidth = 24
        $barBorder.Color = $bar
        $r = $cell.Range
        $r.Text = $label + '  ' + $text
        $r.Font.Name = "Segoe UI"
        $r.Font.Size = 9.5
        $r.Font.Color = $ink
        $r.ParagraphFormat.SpaceBefore = 4
        $r.ParagraphFormat.SpaceAfter = 4
        $r.ParagraphFormat.LineSpacingRule = 0
        $labelRange = $doc.Range($r.Start, ($r.Start + $label.Length + 2))
        $labelRange.Font.Bold = $true
        $labelRange.Font.Color = $bar
        Add-Spacer 4 | Out-Null
    }

    # -------------------------------------------------------------- cover
    $p = Add-Para "PHILIPS VIDEOPAC G7000   ·   VIDEOPAC+ G7400   ·   MAGNAVOX ODYSSEY²"
    $p.Range.Font.Name = "Segoe UI"
    $p.Range.Font.Size = 8.5
    $p.Range.Font.Color = $gray
    $p.Range.ParagraphFormat.Alignment = 1
    $p.Range.ParagraphFormat.SpaceBefore = $word.CentimetersToPoints(0.6)
    $p.Range.ParagraphFormat.SpaceAfter = 5

    $p = Add-Para ""
    $p.Range.Font.Size = 2
    $p.Range.ParagraphFormat.SpaceBefore = 0
    $p.Range.ParagraphFormat.SpaceAfter = 0
    $p.Range.ParagraphFormat.Borders.Item(-3).LineStyle = 1
    $p.Range.ParagraphFormat.Borders.Item(-3).LineWidth = 6
    $p.Range.ParagraphFormat.Borders.Item(-3).Color = $navy

    $p = Add-Para ""
    $p.Range.ParagraphFormat.Alignment = 1
    $p.Range.ParagraphFormat.SpaceBefore = $word.CentimetersToPoints(2.2)
    $p.Range.ParagraphFormat.SpaceAfter = $word.CentimetersToPoints(0.5)
    $doc.InlineShapes.AddPicture((Join-Path $manualDir 'images\logo.png'), $false, $true, $p.Range) | Out-Null
    $logo = $doc.InlineShapes.Item($doc.InlineShapes.Count)
    $logo.Width = $word.CentimetersToPoints(7.4)
    $logo.Height = $word.CentimetersToPoints(7.4)

    $p = Add-Para "O2EM-NG"
    $p.Range.Font.Name = "Segoe UI"
    $p.Range.Font.Size = 46
    $p.Range.Font.Bold = $true
    $p.Range.Font.Color = $navy
    $p.Range.ParagraphFormat.Alignment = 1
    $p.Range.ParagraphFormat.SpaceBefore = 0
    $p.Range.ParagraphFormat.SpaceAfter = 0

    $p = Add-Para "User Manual"
    $p.Range.Font.Name = "Segoe UI"
    $p.Range.Font.Size = 25
    $p.Range.Font.Bold = $false
    $p.Range.Font.Color = $red
    $p.Range.ParagraphFormat.Alignment = 1
    $p.Range.ParagraphFormat.SpaceBefore = 0
    $p.Range.ParagraphFormat.SpaceAfter = 8

    $p = Add-Para ""
    $p.Range.Font.Size = 2
    $p.Range.ParagraphFormat.Alignment = 1
    $p.Range.ParagraphFormat.SpaceAfter = 8
    $p.Range.ParagraphFormat.LeftIndent = $word.CentimetersToPoints(5.8)
    $p.Range.ParagraphFormat.RightIndent = $word.CentimetersToPoints(5.8)
    $p.Range.ParagraphFormat.Borders.Item(-3).LineStyle = 1
    $p.Range.ParagraphFormat.Borders.Item(-3).LineWidth = 8
    $p.Range.ParagraphFormat.Borders.Item(-3).Color = $gold

    $p = Add-Para "Beta 5  –  v5.1.0"
    $p.Range.Font.Name = "Segoe UI"
    $p.Range.Font.Size = 14
    $p.Range.Font.Bold = $true
    $p.Range.Font.Color = $ink
    $p.Range.ParagraphFormat.Alignment = 1
    $p.Range.ParagraphFormat.SpaceAfter = 5

    $p = Add-Para "Philips Videopac G7000   ·   Videopac+ G7400   ·   Magnavox Odyssey²"
    $p.Range.Font.Name = "Segoe UI"
    $p.Range.Font.Size = 10.5
    $p.Range.Font.Color = $gray
    $p.Range.ParagraphFormat.Alignment = 1
    $p.Range.ParagraphFormat.SpaceAfter = 0

    $p = Add-Para "A modern reimagining of the classic O2EM emulator"
    $p.Range.Font.Name = "Segoe UI"
    $p.Range.Font.Size = 9.5
    $p.Range.Font.Italic = $true
    $p.Range.Font.Color = $gray
    $p.Range.ParagraphFormat.Alignment = 1
    $p.Range.ParagraphFormat.SpaceBefore = 14
    $p.Range.ParagraphFormat.SpaceAfter = 0

    $p = Add-Para ""
    $p.Range.Font.Size = 2
    $p.Range.ParagraphFormat.SpaceBefore = $word.CentimetersToPoints(3.4)
    $p.Range.ParagraphFormat.SpaceAfter = 0

    $p = Add-Para "Copyright © 2026 Bengt-Ove Peltz"
    $p.Range.Font.Name = "Segoe UI"
    $p.Range.Font.Size = 8.5
    $p.Range.Font.Color = $gray
    $p.Range.ParagraphFormat.Alignment = 1
    $p.Range.ParagraphFormat.SpaceAfter = 1

    $p = Add-Para "https://o2em-ng.eu   ·   github.com/bengtovepeltz-design/O2EM-NG"
    $p.Range.Font.Name = "Segoe UI"
    $p.Range.Font.Size = 8.5
    $p.Range.Font.Color = $gray
    $p.Range.ParagraphFormat.Alignment = 1
    $p.Range.ParagraphFormat.SpaceAfter = 0

    # ---------------------------------------------------------- contents
    $p = Add-Para "Contents"
    $p.Range.Font.Name = "Segoe UI"
    $p.Range.Font.Size = 25
    $p.Range.Font.Bold = $true
    $p.Range.Font.Color = $navy
    $p.Range.ParagraphFormat.PageBreakBefore = $true
    $p.Range.ParagraphFormat.SpaceBefore = 0
    $p.Range.ParagraphFormat.SpaceAfter = 10

    $tocSlotIndex = $doc.Paragraphs.Count + 1
    $slot = $doc.Paragraphs.Add()
    $slot.Range.Font.Size = 9

    # ----------------------------------------------------------- content
    $lines = Get-Content -Path $contentPath -Encoding UTF8
    $tableHead = $null
    $tableRows = @()
    $figureCaptionPending = $false

    foreach ($raw in $lines) {
        $line = $raw.TrimEnd()
        if ($line -eq '') {
            if ($null -ne $tableHead) {
                Add-Table $tableHead $tableRows
                $tableHead = $null
                $tableRows = @()
            }
            continue
        }
        if ($line.StartsWith('ROW|')) {
            if ($null -eq $tableHead) { continue }
            $tableRows += ,($line.Substring(4) -split '\|')
            continue
        }
        if ($null -ne $tableHead) {
            Add-Table $tableHead $tableRows
            $tableHead = $null
            $tableRows = @()
        }

        if ($line.StartsWith('# ')) {
            $parts = $line.Substring(2) -split '\|', 2
            $label = $parts[0]
            $title = if ($parts.Count -gt 1) { $parts[1] } else { '' }
            if ($label -match '^Chapter\s+(\d+)$') { $heading = "$($matches[1]).  $title" }
            elseif ($label -match '^Appendix\s+([A-Z])$') { $heading = "Appendix $($matches[1]).  $title" }
            else { $heading = "$label.  $title" }
            $p = Add-Para $heading
            $p.Range.Style = -2
            continue
        }
        if ($line.StartsWith('## ')) {
            $p = Add-Para $line.Substring(3)
            $p.Range.Style = -3
            continue
        }
        if ($line.StartsWith('### ')) {
            $p = Add-Para $line.Substring(4)
            $p.Range.Font.Name = "Segoe UI"
            $p.Range.Font.Size = 11.5
            $p.Range.Font.Bold = $true
            $p.Range.Font.Color = $red
            $p.Range.ParagraphFormat.SpaceBefore = 10
            $p.Range.ParagraphFormat.SpaceAfter = 3
            $p.Range.ParagraphFormat.KeepWithNext = $true
            continue
        }
        if ($line.StartsWith('TABLE|')) {
            $tableHead = @($line.Substring(6) -split '\|')
            $tableRows = @()
            continue
        }
        if ($line.StartsWith('IMG|')) {
            $parts = $line -split '\|'
            $imgPath = Join-Path $manualDir $parts[1]
            $caption = if ($parts.Count -gt 2) { $parts[2] } else { '' }
            $widthCm = if ($parts.Count -gt 3) { [double]($parts[3].Replace(',', '.')) } else { 16.0 }
            if ($widthCm -gt 16.6) { $widthCm = 16.6 }
            $p = Add-Para ""
            $p.Range.ParagraphFormat.Alignment = 1
            $p.Range.ParagraphFormat.SpaceBefore = 8
            $p.Range.ParagraphFormat.SpaceAfter = 2
            $p.Range.ParagraphFormat.KeepWithNext = $true
            Add-Type -AssemblyName System.Drawing
            $imgInfo = [System.Drawing.Image]::FromFile($imgPath)
            $ratio = $imgInfo.Height / $imgInfo.Width
            $imgInfo.Dispose()
            $shape = $doc.InlineShapes.AddPicture($imgPath, $false, $true, $p.Range)
            $shape.LockAspectRatio = 0
            $shape.Width = $word.CentimetersToPoints($widthCm)
            $shape.Height = $word.CentimetersToPoints($widthCm * $ratio)
            if ($caption -ne '') {
                $c = Add-Para $caption
                $c.Range.Font.Name = "Segoe UI"
                $c.Range.Font.Size = 8.5
                $c.Range.Font.Italic = $true
                $c.Range.Font.Color = $gray
                $c.Range.ParagraphFormat.Alignment = 1
                $c.Range.ParagraphFormat.SpaceAfter = 10
            }
            $figureCaptionPending = $false
            continue
        }
        if ($line.StartsWith('NOTE|')) {
            Add-Callout 'NOTE' $line.Substring(5) $noteBg (C 52 101 164)
            continue
        }
        if ($line.StartsWith('TIP|')) {
            Add-Callout 'TIP' $line.Substring(4) $tipBg (C 46 125 79)
            continue
        }
        if ($line.StartsWith('WARN|')) {
            Add-Callout 'IMPORTANT' $line.Substring(5) $warnBg (C 176 106 26)
            continue
        }
        if ($line.StartsWith('QUOTE|')) {
            $p = Add-Para $line.Substring(6)
            $p.Range.Font.Name = "Consolas"
            $p.Range.Font.Size = 8.5
            $p.Range.Font.Color = (C 55 55 55)
            $p.Range.ParagraphFormat.LeftIndent = $word.CentimetersToPoints(0.8)
            $p.Range.ParagraphFormat.SpaceBefore = 1
            $p.Range.ParagraphFormat.SpaceAfter = 1
            continue
        }
        if ($line.StartsWith('- ')) {
            $p = Add-Para ([char]0x2022 + '  ' + $line.Substring(2))
            $p.Range.Font.Name = "Segoe UI"
            $p.Range.Font.Size = 10
            $p.Range.ParagraphFormat.LeftIndent = $word.CentimetersToPoints(0.62)
            $p.Range.ParagraphFormat.FirstLineIndent = $word.CentimetersToPoints(-0.38)
            $p.Range.ParagraphFormat.SpaceBefore = 0
            $p.Range.ParagraphFormat.SpaceAfter = 1.5
            continue
        }

        $p = Add-Para $line
        $p.Range.Font.Name = "Segoe UI"
        $p.Range.Font.Size = 10
        $p.Range.Font.Color = $ink
        $p.Range.ParagraphFormat.SpaceAfter = 5
    }
    if ($null -ne $tableHead) { Add-Table $tableHead $tableRows }

    # -------------------------------------------------------------- TOC
    $doc.Repaginate()
    $slotRange = $doc.Paragraphs.Item($tocSlotIndex).Range
    $slotRange.Collapse(1)
    $toc = $doc.TablesOfContents.Add($slotRange, $true, 1, 2, $true, '', $true, $true, '', $true)
    $toc.UseHyperlinks = $true
    $toc.RightAlignPageNumbers = $true
    $toc.Update()
    $doc.Repaginate()
    $doc.TablesOfContents.Item(1).Update()
    # Keep the contents compact: two pages for the full chapter and section list.
    foreach ($styleId in @(-20, -21)) {
        try {
            $ts = $doc.Styles.Item($styleId)
            $ts.Font.Name = "Segoe UI"
            $ts.Font.Size = 8.5
            $ts.Font.Color = $ink
            $ts.ParagraphFormat.SpaceBefore = 0
            $ts.ParagraphFormat.SpaceAfter = 0
            $ts.ParagraphFormat.LineSpacingRule = 4
            $ts.ParagraphFormat.LineSpacing = 10
            if ($styleId -eq -20) {
                $ts.Font.Bold = $true
                $ts.ParagraphFormat.SpaceBefore = 5
            } else {
                $ts.Font.Bold = $false
                $ts.Font.Size = 8.2
                $ts.ParagraphFormat.LeftIndent = $word.CentimetersToPoints(0.65)
            }
        } catch { }
    }
    $tocRange = $doc.TablesOfContents.Item(1).Range
    $tocRange.Font.Name = "Segoe UI"
    $tocRange.Font.Color = $ink
    $tocRange.ParagraphFormat.SpaceAfter = 0
    $tocRange.ParagraphFormat.LineSpacingRule = 4
    $tocRange.ParagraphFormat.LineSpacing = 10

    # ---------------------------------------------------- header/footer
    $section = $doc.Sections.Item(1)
    $header = $section.Headers.Item(1)
    $hr = $header.Range
    $hr.Text = "O2EM-NG – User Manual`tBeta 5 – v5.1.0"
    $hr.Font.Name = "Segoe UI"
    $hr.Font.Size = 8
    $hr.Font.Color = $gray
    $hr.ParagraphFormat.TabStops.ClearAll()
    $hr.ParagraphFormat.TabStops.Add($word.CentimetersToPoints(16.6), 2, 0) | Out-Null
    $hr.ParagraphFormat.Borders.Item(-3).LineStyle = 1
    $hr.ParagraphFormat.Borders.Item(-3).LineWidth = 4
    $hr.ParagraphFormat.Borders.Item(-3).Color = $rule

    $footer = $section.Footers.Item(1)
    $fr = $footer.Range
    $fr.Text = "Page "
    $fr.Font.Name = "Segoe UI"
    $fr.Font.Size = 8
    $fr.Font.Color = $gray
    $footer.Range.ParagraphFormat.Alignment = 1
    $fr.Collapse(0)
    $doc.Fields.Add($fr, 33) | Out-Null
    $fr = $footer.Range
    $fr.Collapse(0)
    $fr.InsertAfter(" of ")
    $fr = $footer.Range
    $fr.Collapse(0)
    $doc.Fields.Add($fr, 26) | Out-Null
    $footer.Range.Fields.Update() | Out-Null

    $doc.Repaginate()
    $doc.TablesOfContents.Item(1).UpdatePageNumbers()
    $doc.Repaginate()
    $footer.Range.Fields.Update() | Out-Null

    $doc.SaveAs2($docxPath, 16)
    $doc.ExportAsFixedFormat($OutPdf, 17, $false, 0, 0, 0, 0, 0, $true, $true, 1, $true, $true, $false)
    $pages = $doc.ComputeStatistics(2)
    $doc.Close(0)
    Write-Output ("PAGES=" + $pages)
}
finally {
    $word.Quit()
    [System.Runtime.InteropServices.Marshal]::ReleaseComObject($word) | Out-Null
    [GC]::Collect()
    [GC]::WaitForPendingFinalizers()
}
Write-Output ("PDF=" + $OutPdf)
Write-Output ("DOCX=" + $docxPath)
