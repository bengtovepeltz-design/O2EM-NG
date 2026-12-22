#pragma once

namespace o2em::ng {

// Runs the bounded NG diagnostic harness when O2EM_NG_DIAG is set.
// Returns false (and does nothing) otherwise.
bool RunNgNightmareDiagIfRequested(int& result);

} // namespace o2em::ng
