#!/usr/bin/bash

# path variables
PROGRAM_NAME="$0"
PROGRAM_DIRNAME=$(dirname "$PROGRAM_NAME")
UTILS_INCLUDE_DIR="$PROGRAM_DIRNAME/utils/cpp"

# constants
SRC_EXT="cpp"
IN_EXT="txt"
OUT_EXT="out"
COMPILE_COMMAND="g++"
COMPILE_FLAGS="-std=c++23 -O2 -Wall -Wextra -Wpedantic -Werror -I$UTILS_INCLUDE_DIR"
COMPILE_OUT_FLAG="-o"

# runtime variables
YEAR=""
FILENAME=""
INPUTFILENAME=""
OUTPUTFILENAME=""
COMPILE_ONLY="0"
MEASURE_TIME="0"

print_usage(){
    echo "Usage: $PROGRAM_NAME YEAR FILENAME [-i INPUTFILENAME] [-o OUTPUTFILENAME] [--compile-only] [--measure-time]"
    echo "   or: $PROGRAM_NAME -h"
    echo
    echo "Parameters:"
    echo "        YEAR              subfolder in this folder to search the sources in"
    echo "        FILENAME          source file (without extension) in the specified subfolder"
    echo "        INPUTFILENAME     text file (without extension) in the specified subfolder to use as input"
    echo "                          (if not specified, uses the value from FILENAME)"
    echo "        OUTPUTFILENAME    file name (without extension) in the specified subfolder to save the output to"
    echo "                          (if not specified, uses the value from INPUTFILENAME)"
}

debug_values(){
    echo "YEAR $YEAR"
    echo "FILENAME $FILENAME"
    echo "INPUTFILENAME $INPUTFILENAME"
    echo "OUTPUTFILENAME $OUTPUTFILENAME"
    echo "COMPILE_ONLY $COMPILE_ONLY"
    echo "MEASURE_TIME $MEASURE_TIME"
}

missing_value(){
    echo "ERROR: Missing value for parameter \"$1\""
    print_usage
    exit 1
}

unknown_parameter(){
    echo "ERROR: Unknown parameter \"$1\""
    print_usage
    exit 1
}

should_compile(){
    local SRC_FILE="$1"
    local EXE_FILE="$2"

    if [ ! -f "$EXE_FILE" ]; then
        echo 1
        return
    fi

    local DATE_SAVED=$(date -r "$SRC_FILE" "+%Y%m%d%H%M%S")
    local DATE_COMPILED=$(date -r "$EXE_FILE" "+%Y%m%d%H%M%S")

    if [ "$DATE_SAVED" -gt "$DATE_COMPILED" ]; then
        echo 1
    else
        echo 0
    fi
}

compile_and_run_file(){
    local SRC_FILE="$PROGRAM_DIRNAME/$YEAR/$FILENAME.$SRC_EXT"
    local EXE_FILE="$PROGRAM_DIRNAME/$YEAR/$FILENAME"
    local IN_FILE="$PROGRAM_DIRNAME/$YEAR/$INPUTFILENAME.$IN_EXT"
    local OUT_FILE=""
    if [ "$OUTPUTFILENAME" != "" ]; then
        OUT_FILE="$PROGRAM_DIRNAME/$YEAR/$OUTPUTFILENAME.$OUT_EXT"
    fi

    if [ ! -f "$SRC_FILE" ]; then
        echo "ERROR: Source file \"$SRC_FILE\" does not exist"
        exit 1
    fi

    local DO_COMPILE=$(should_compile "$SRC_FILE" "$EXE_FILE")
    if [ "$DO_COMPILE" -ne 0 ]; then
        echo "Compiling file \"$SRC_FILE\"..."
        eval "$COMPILE_COMMAND $COMPILE_FLAGS $COMPILE_OUT_FLAG $EXE_FILE $SRC_FILE"
        local COMPILE_STATUS="$?"
        if [ "$COMPILE_STATUS" -ne 0 ]; then
            echo
            echo "Compilation failed with exit code $COMPILE_STATUS, aborting"
            exit "$COMPILE_STATUS"
        else
            echo "Compilation successful"
        fi
    else
        echo "Skipping compilation, no changes since last compilation"
    fi

    if [ "$COMPILE_ONLY" -eq 0 ]; then
        local RUN_COMMAND="$EXE_FILE <$IN_FILE"
        if [ "$OUT_FILE" != "" ]; then
            RUN_COMMAND="$RUN_COMMAND >$OUT_FILE"
        fi
        if [ "$MEASURE_TIME" -ne 0 ]; then
            RUN_COMMAND="time $RUN_COMMAND"
        fi

        echo "Running program \"$RUN_COMMAND\"..."
        eval "$RUN_COMMAND"
        local RUN_STATUS="$?"
        if [ "$RUN_STATUS" -ne 0 ]; then
            echo
            echo "Run failed with exit code $RUN_STATUS, aborting"
            exit "$RUN_STATUS"
        else
            echo "Run successful"
        fi
    else
        echo "Skipping run"
    fi
}

parse_args(){
    if [ "$1" = "-h" ]; then
        print_usage
        exit 0
    fi

    while [ "$#" -ne 0 ]; do
        case "$1" in
            -i)
                shift
                if [ "$#" -eq 0 ]; then
                    missing_value "INPUTFILENAME"
                fi
                INPUTFILENAME="$1"
                ;;
            -o)
                shift
                if [ "$#" -eq 0 ]; then
                    missing_value "OUTPUTFILENAME"
                fi
                OUTPUTFILENAME="$1"
                ;;
            --compile-only)
                COMPILE_ONLY="1"
                ;;
            --measure-time)
                MEASURE_TIME="1"
                ;;
            -*)
                unknown_parameter "$1"
                ;;
            *)
                if [ "$YEAR" = "" ]; then
                    YEAR="$1"
                elif [ "$FILENAME" = "" ]; then
                    FILENAME="$1"
                else
                    unknown_parameter "$1"
                fi
                ;;
        esac
        shift
    done

    if [ "$YEAR" = "" ]; then
        missing_value "YEAR"
    elif [ "$FILENAME" = "" ]; then
        missing_value "FILENAME"
    fi

    if [ "$INPUTFILENAME" = "" ]; then
        INPUTFILENAME="$FILENAME"
    fi
}

parse_args "$@"
compile_and_run_file
