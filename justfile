cc := "g++"
flags := "-std=c++20 -Wall -Wextra"
src := "main.cpp"
out := "main"

build:
    {{cc}} {{flags}} {{src}} -o {{out}}

run: build
    ./{{out}}

clean:
    rm -f {{out}}
