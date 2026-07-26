INPUT_FILE="main.c"
OUTPUT_FILE="web_main.c"

{
    printf '#include <stddef.h>\n'
    printf '#include <stdint.h>\n'
    printf '#include <raylib.h>\n'
    printf '#include <raymath.h>\n'
    tail -n +3 "$INPUT_FILE"
} > "$OUTPUT_FILE"
