build:
	gcc -Wall -Wextra -std=c23 -I include -Llib/lib-universal -lglfw3 -framework OpenGL -framework Cocoa -framework IOKit -framework CoreVideo -framework QuartzCore ./src/main.c -o ./bin/crender

run:
	./bin/crender
