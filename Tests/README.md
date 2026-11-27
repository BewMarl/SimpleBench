# Unit tests

This project uses GoogleTest for test cases and FFF (Fake Function Framework) to fake C functions. Tests are C++ files that can exercise C code without opening a real window or depending on hardware.

## Enable and run tests

From the repository root, configure with unit tests enabled:

```powershell
cmake -S . -B build -DSIMPLEBENCH_BUILD_TESTS=ON
```

The first test configuration fetches the pinned GoogleTest and FFF versions, so Git and an internet connection are required. Normal application builds leave tests disabled and do not fetch these dependencies.

Build and run the test suite:

```powershell
cmake --build build --target SimpleBenchTests
ctest --test-dir build --output-on-failure
```

Run one test by name:

```powershell
ctest --test-dir build -R "UiTest.PollReturnsWindowDriverStatus" --output-on-failure
```

In VS Code, configure CMake with `SIMPLEBENCH_BUILD_TESTS=ON`, build `SimpleBenchTests`, then run tests from the CMake Test Explorer.

## Add a test

1. Add a test case to an existing file such as `ui_test.cpp`, or create another `*_test.cpp` file in this directory.
2. Register every new test source in `add_executable(SimpleBenchTests ...)` in `Tests/CMakeLists.txt`.
3. Use GoogleTest's `TEST` or `TEST_F` macros. Use `EXPECT_*` for checks that should allow the test to continue, and `ASSERT_*` when later steps require that check to pass.
4. Reconfigure, build `SimpleBenchTests`, and run CTest.

For code that depends on a driver, use FFF fakes instead of starting the real device or window. Fakes are declared in the `extern "C"` block at the top of `ui_test.cpp`. In the fixture's `SetUp`, reset each fake with `RESET_FAKE(name)` and clear call history with `FFF_RESET_HISTORY()`. In a test, set a fake's `return_val`, call the code under test, then check its `call_count` and captured `argN_val` values.

For example, the UI tests fake `sb_window_create` and `sb_window_poll`. This lets them verify that the UI initializes and polls the window driver without displaying a real window. Keep each test independent, and clean up UI state in the fixture's `TearDown`.
