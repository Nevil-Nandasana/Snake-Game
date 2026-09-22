# Five Test Smells

## 1. Mystery Guest
The test uses external resources (files, databases, network) that are not visible
in the test body. The reader cannot understand the test without tracking down the
hidden dependency.

**Fix:** Inline the data or use a builder / helper that makes it explicit.

## 2. Resource Optimism
The test assumes an external resource (file, server, directory) will exist and be
in a specific state. If the resource is missing or stale, the test fails for the
wrong reason.

**Fix:** Create the resource in the test's own setup; tear it down in cleanup.

## 3. General Fixture
The `SetUp()` / shared fixture creates far more state than any single test needs.
Tests become hard to read because the reader must mentally filter out irrelevant
fields.

**Fix:** Move setup into per-test helpers; each test builds only what it needs.

## 4. Eager Test
A single test method verifies multiple, unrelated behaviours. When it fails you
do not know which behaviour broke.

**Fix:** Split into one test per behaviour (one logical assert per test).

## 5. Assertion Roulette
A test contains multiple assertions with no distinguishing message. When one
fails, the developer cannot tell which assertion triggered the failure without
reading line numbers.

**Fix:** Add a message string to each assertion, or split into separate tests.
