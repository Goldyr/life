run: 
	gcc -O3 -o life.o src/game.c -I./include -L./lib -lraylib -lm -Wall -Wextra 
debug: 
	gcc -g -o life.o src/game.c -I./include -L./lib -lraylib -lm -Wall -Wextra 
