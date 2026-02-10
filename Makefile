run: 
	gcc -o life.o src/game.c src/print.c -I./include -L./lib -lraylib -lm -Wall -Wextra 
