#!/bin/bash

export PATH="$PATH:$HOME/.platformio/penv/bin"

echo "Checking C++ Formatting in src include lib test"
CLANG_FORMAT_BIN=$(find ~/.vscode/extensions/ms-vscode.cpptools-*/LLVM/bin -name "clang-format" -type f -executable 2>/dev/null | sort -V | tail -n 1)
find src include lib test \
    -type f \( -name "*.cpp" -o -name "*.c" -o -name "*.h" -o -name "*.hpp" \) \
    -print0 | xargs -0 $CLANG_FORMAT_BIN --dry-run -Werror
FORMAT_RESULT=$?

if [ $FORMAT_RESULT -ne 0 ]; then
    echo "================================================="
    echo "❌ FORMATTING FAILED"
    echo "================================================="
    exit 1
else
    echo "✅ Formating CHECKS PASSED"
fi

declare -A seen
items=()

add_unique() {
  local word="$1"
  if [[ -z "${seen[$word]}" ]]; then
    seen["$word"]=1
    items+=("$word")
  fi
}

if [[ $1 == "N" ]] ; then
    echo "! Skipping coverage"
    cov=0
    shift
else
    cov=1
fi

if [[ $1 == "X" ]] ; then
    echo "! Skipping Native"
    shift
else
    add_unique "native" # always do native first
fi

for item in "${@}" ; do
    add_unique "${item}"
done

for item in "${items[@]}"; do

    # if you prefix name with a - it only gets compiled
    if [[ ${item:0:1} == "-" ]] ; then
        comp_only=1
        item=${item:1}
    else 
        comp_only=0
    fi

    echo "Cleaning: ${item}"
    pio run -e "${item}" -t clean
    TEST_RESULT=$?

    if [ $TEST_RESULT -ne 0 ]; then
        echo "================================================="
        echo "❌ CLEAN FAILED"
        echo "================================================="
        exit 1
    else
        echo "✅ Clean PASSED: ${item}"
    fi

    echo "Compiling: ${item}"
    pio run -e "${item}"
    TEST_RESULT=$?

    if [ $TEST_RESULT -ne 0 ]; then
        echo "================================================="
        echo "❌ COMPILE FAILED"
        echo "================================================="
        exit 1
    else
        echo "✅ Compile PASSED: ${item}"
    fi

    echo "Static Analysis: ${item}"
    pio check -e "${item}" --fail-on-defect=medium
    CHECK_RESULT=$?

    if [ $CHECK_RESULT -ne 0 ]; then
        echo "================================================="
        echo "❌ STATIC ANALYSIS FAILED"
        echo "================================================="
        exit 1
    else
        echo "✅ Static analysis PASSED: ${item}"
    fi

    if [[ $comp_only == 1 ]] ; then
        continue
    fi

    echo "Running unit tests: ${item}"
    pio test -e "${item}"
    TEST_RESULT=$?

    if [ $TEST_RESULT -ne 0 ]; then
        echo "================================================="
        echo "❌ RUNNING UNIT TESTS FAILED"
        echo "================================================="
        exit 1
    else
        echo "✅ Running unit tests PASSED: ${item}"
    fi

done

if [[ $cov == 1 ]] ; then
    echo "Genrating Coverage"
    pio run -e native -t coverage
    CHECK_RESULT=$?

    if [ $CHECK_RESULT -ne 0 ]; then
        echo "================================================="
        echo "❌ Generating Coverage FAILED"
        echo "================================================="
        exit 1
    else
        echo "✅ Generating Coverage PASSED"
    fi
fi

echo "✅ ALL CHECKS PASSED"
exit 0
