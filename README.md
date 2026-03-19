# LIFE
1920x1080 Conway Game of Life implementation using C and raylib. <br>
On startup it plays a random pattern that lasts until you quit. <br>
ESC to quit.

## install & run:
install<br>
`
make
`

run<br>
`
./life
`
<br>
on game.c you can find these to modify the random generation 

`
#define RANDOM_GENERATION_NUMBER 500000
//0 = disabled
#define RANDOM_SEED 0
`

## rules:
- The immediate neighbors of a cell are those cells occupying the eight horizontally, vertically, and diagonally adjacent cells.
- If a LIFE cell has fewer than two immediate neighbors, it dies of loneliness. If a LIFE cell has more than three immediate neighbors, it dies of overcrowding.
- If an empty square has exactly three LIFE cells as immediate neighbors, a new cell is born in the square.

## thoughts:
replaced the matrix in 2D to a single array size(WIDTH * HEIGHT) with an offset of (y * WIDTH + x) way easier to use<br>
works in small resolutions<br>
Creating a Image then converting it to a Texture to just draw the small changes instead of DrawPixel every cell gave, boost on perf<br>
memcpy all the matrix instead of copying each item one by one<br>
10 fps im still checking all cells neighbours in 1920x1080 tho, gonna try making a list to check only cells alive<br>
LinkedList were not that good of an idea since malloc on each loop slows down with many alive<br>
Added a visited array to help neighbours by checking last generation visited instead of checking for the offset value, perf boost<br>
DynamicArrays were the best on performance hangers<br>
found a small bug when finding neigbhours there was a small conversion from unsigned to signed that could sometimes give unexpected values<br>

### links:
https://conwaylife.com/<br>
https://en.wikipedia.org/wiki/Row-_and_column-major_order<br>
