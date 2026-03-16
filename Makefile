run: 
	gcc -g -O2 -o life.o src/game.c -I./include -L./lib -lraylib -lm -Wall -Wextra 
