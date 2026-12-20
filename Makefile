line:
	gcc -Wall -Wextra -std=c23 \
		-I include -Llib/ -lSDL3 \
		-framework Cocoa \
		-framework IOKit \
		-framework CoreVideo \
		-framework QuartzCore \
		-framework Metal \
		-framework AudioToolbox \
		-framework CoreAudio \
		-framework AVFoundation \
		-framework CoreMedia \
		-framework ForceFeedback \
		-framework GameController \
		-framework CoreHaptics \
		-framework Carbon \
		-framework UniformTypeIdentifiers \
		./demos/line/main.c ./src/gl.c -o ./bin/demo_line \
		&& ./bin/demo_line

triangle:
	gcc -Wall -Wextra -std=c23 \
		-I include -Llib/ -lSDL3 \
		-framework Cocoa \
		-framework IOKit \
		-framework CoreVideo \
		-framework QuartzCore \
		-framework Metal \
		-framework AudioToolbox \
		-framework CoreAudio \
		-framework AVFoundation \
		-framework CoreMedia \
		-framework ForceFeedback \
		-framework GameController \
		-framework CoreHaptics \
		-framework Carbon \
		-framework UniformTypeIdentifiers \
		./demos/triangle/main.c ./src/gl.c -o ./bin/demo_triangle \
		&& ./bin/demo_triangle

circle:
	gcc -Wall -Wextra -std=c23 \
		-I include -Llib/ -lSDL3 \
		-framework Cocoa \
		-framework IOKit \
		-framework CoreVideo \
		-framework QuartzCore \
		-framework Metal \
		-framework AudioToolbox \
		-framework CoreAudio \
		-framework AVFoundation \
		-framework CoreMedia \
		-framework ForceFeedback \
		-framework GameController \
		-framework CoreHaptics \
		-framework Carbon \
		-framework UniformTypeIdentifiers \
		./demos/circle/main.c ./src/gl.c -o ./bin/demo_circle \
		&& ./bin/demo_circle

animation:
	gcc -Wall -Wextra -std=c23 \
		-I include -Llib/ -lSDL3 \
		-framework Cocoa \
		-framework IOKit \
		-framework CoreVideo \
		-framework QuartzCore \
		-framework Metal \
		-framework AudioToolbox \
		-framework CoreAudio \
		-framework AVFoundation \
		-framework CoreMedia \
		-framework ForceFeedback \
		-framework GameController \
		-framework CoreHaptics \
		-framework Carbon \
		-framework UniformTypeIdentifiers \
		./demos/animation/main.c ./src/gl.c -o ./bin/demo_animation \
		&& ./bin/demo_animation

cube:
	gcc -Wall -Wextra -std=c23 \
		-I include -Llib/ -lSDL3 \
		-framework Cocoa \
		-framework IOKit \
		-framework CoreVideo \
		-framework QuartzCore \
		-framework Metal \
		-framework AudioToolbox \
		-framework CoreAudio \
		-framework AVFoundation \
		-framework CoreMedia \
		-framework ForceFeedback \
		-framework GameController \
		-framework CoreHaptics \
		-framework Carbon \
		-framework UniformTypeIdentifiers \
		./demos/cube/main.c ./src/gl.c ./src/vec.c ./src/camera.c -o ./bin/demo_cube \
		&& ./bin/demo_cube


zbuffer:
	gcc -Wall -Wextra -std=c23 \
		-I include -Llib/ -lSDL3 \
		-framework Cocoa \
		-framework IOKit \
		-framework CoreVideo \
		-framework QuartzCore \
		-framework Metal \
		-framework AudioToolbox \
		-framework CoreAudio \
		-framework AVFoundation \
		-framework CoreMedia \
		-framework ForceFeedback \
		-framework GameController \
		-framework CoreHaptics \
		-framework Carbon \
		-framework UniformTypeIdentifiers \
		./demos/zbuffer/main.c ./src/gl.c ./src/vec.c ./src/camera.c -o ./bin/demo_zbuffer \
		&& ./bin/demo_zbuffer
