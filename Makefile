

CC = gcc
RAYLIB = C:/raylib/raylib/src
CFLAGS = -Wall -Iinclude -I$(RAYLIB)
LIBS = -L$(RAYLIB) -lraylib -lopengl32 -lgdi32 -lwinmm


game.exe: src/*.c include/*.h
	$(CC) src/*.c -o game.exe $(CFLAGS) $(LIBS)


run: game.exe
	./game.exe


clean:
	rm -f game.exe
