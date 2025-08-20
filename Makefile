CC = gcc
CFLAGS = -Wall -g -std=c99
LIBS = -lpthread 

all: producer consumer

producer: producer.c
	$(CC) $(CFLAGS) -o producer producer.c $(LIBS)

consumer: consumer.c
	$(CC) $(CFLAGS) -o consumer consumer.c $(LIBS)

clean:
	rm -f producer consumer
	touch shmfile

run: all
	@echo "Producer ve Consumer'ı farklı terminallerde çalıştırın:"
	@echo "Terminal 1: ./producer"
	@echo "Terminal 2: ./consumer"

.PHONY: all clean run