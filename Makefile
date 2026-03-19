run: 
	gcc -O3 -o life src/game.c -I./include -L./lib -lraylib -lm -Wall -Wextra 
debug: 
	gcc -g -o life src/game.c -I./include -L./lib -lraylib -lm -Wall -Wextra 
