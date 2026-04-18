CC = gcc
CFLAGS = -Wall
LIBS = -lraylib -lm -lX11

DEPS = src/shared.h src/screens.h src/gameplay.h src/credits.h src/utf8.h

all: bin/game

bin/game: bin/main.o bin/shared.o bin/screens.o bin/gameplay.o bin/credits.o bin/utf8.o
	$(CC) -o bin/game $(OBJS) $(CFLAGS) $(LIBS)

bin/main.o: src/main.c $(DEPS)
	$(CC) -c -o $@ src/main.c $(CFLAGS) $(LIBS)

bin/shared.o: src/shared.c $(DEPS)
	$(CC) -c -o $@ src/shared.c $(CFLAGS) $(LIBS)

bin/screens.o: src/screens.c $(DEPS)
	$(CC) -c -o $@ src/screens.c $(CFLAGS) $(LIBS)

bin/gameplay.o: src/gameplay.c $(DEPS)
	$(CC) -c -o $@ src/gameplay.c $(CFLAGS) $(LIBS)

bin/credits.o: src/credits.c $(DEPS)
	$(CC) -c -o $@ src/credits.c $(CFLAGS) $(LIBS)

bin/utf8.o: src/utf8.c $(DEPS)
	$(CC) -c -o $@ src/utf8.c $(CFLAGS) $(LIBS)
