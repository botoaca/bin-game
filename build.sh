set -xe

gcc -o bin-game main.c -Wall -Wextra -lraylib -lopengl32 -lgdi32 -lwinmm
