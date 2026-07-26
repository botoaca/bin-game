set -xe

mkdir -p web-build
emcc -o web-build/bin-game.html web_main.c -Os -Wall libraylib.web.a -Iweb-raylib/src -Lraylib -s USE_GLFW=3 -s ASYNCIFY --shell-file smallestshell.html --preload-file assets -DPLATFORM_WEB
