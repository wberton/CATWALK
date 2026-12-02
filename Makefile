CC = gcc

CFLAGS = -Wall -g

TARGET = CATWALK

ALLEGRO = allegro-5 allegro_font-5 allegro_image-5 allegro_ttf-5 allegro_main-5

CFLAGS += $(shell pkg-config --cflags $(ALLEGRO))

LDLIBS = $(shell pkg-config --libs $(ALLEGRO))

all: $(TARGET)

CATWALK: $(TARGET).o Assets.o Joystick.o Obstacles.o Player.o Screen.o 
	$(CC) $(CFLAGS) $^ -o $@ $(LDLIBS)

CATWALK.o: $(TARGET).c Assets.h Joystick.h Obstacles.h Player.h Screen.h
	$(CC) $(CFLAGS) -c CATWALK.c

Assets.o: Assets.c Assets.h
	$(CC) $(CFLAGS) -c Assets.c

Joystick.o: Joystick.c Joystick.h
	$(CC) $(CFLAGS) -c Joystick.c

Obstacles.o: Obstacles.c Obstacles.h
	$(CC) $(CFLAGS) -c Obstacles.c

Player.o: Player.c Player.h
	$(CC) $(CFLAGS) -c Player.c

Screen.o: Screen.c Screen.h
	$(CC) $(CFLAGS) -c Screen.c

run: $(TARGET)
	./$(TARGET)

clean:
	rm -f *.o $(TARGET)

tgz:
	tar zcvf $(TARGET).tgz *.c *.h Makefile assets/

valgrind: $(TARGET)
	valgrind --leak-check=full --show-leak-kinds=all --track-origins=yes --verbose --log-file=valgrind_log.txt ./$(TARGET)