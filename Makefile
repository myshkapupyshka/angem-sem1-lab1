geometry: main.o grid.o raster.o fill.o io.o test.o
	gcc main.o grid.o raster.o fill.o io.o test.o -o geometry -lm

main.o: main.c geometry.h test.h
	gcc main.c -c

grid.o: grid.c geometry.h
	gcc grid.c -c

raster.o: raster.c geometry.h
	gcc raster.c -c

fill.o: fill.c geometry.h
	gcc fill.c -c

io.o: io.c geometry.h
	gcc io.c -c

test.o: test.c test.h geometry.h
	gcc test.c -c

run: geometry
	./geometry

clean:
	rm -f *.o geometry

.PHONY: run clean
