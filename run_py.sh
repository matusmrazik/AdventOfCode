#!/usr/bin/bash

# path variables
PROGRAM_NAME="$0"
PROGRAM_DIRNAME=$(dirname "$PROGRAM_NAME")

# constants
SRC_EXT="py"
IN_EXT="txt"
OUT_EXT="out"
INTERPRETER_COMMAND="python3"
INTERPRETER_FLAGS=""

# runtime variables
YEAR=""
FILENAME=""
INPUTFILENAME=""
OUTPUTFILENAME=""
MEASURE_TIME="0"

print_usage(){
    echo "Usage: $PROGRAM_NAME YEAR FILENAME [-i INPUTFILENAME] [-o OUTPUTFILENAME] [--measure-time]"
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

run_file(){
    local SRC_FILE="$PROGRAM_DIRNAME/$YEAR/$FILENAME.$SRC_EXT"
    local IN_FILE="$PROGRAM_DIRNAME/$YEAR/$INPUTFILENAME.$IN_EXT"
    local OUT_FILE=""
    if [ "$OUTPUTFILENAME" != "" ]; then
        OUT_FILE="$PROGRAM_DIRNAME/$YEAR/$OUTPUTFILENAME.$OUT_EXT"
    fi

    if [ ! -f "$SRC_FILE" ]; then
        echo "ERROR: Source file \"$SRC_FILE\" does not exist"
        exit 1
    fi

    local RUN_COMMAND=$(echo "$INTERPRETER_COMMAND $INTERPRETER_FLAGS $SRC_FILE <$IN_FILE" | xargs)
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
run_file
