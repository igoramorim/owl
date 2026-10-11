build:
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
		./src/main.c -o ./bin/crender

run:
	./bin/crender
