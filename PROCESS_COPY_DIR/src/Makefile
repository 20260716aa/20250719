CC = gcc
CFLAGS = -I../include -Wall -g

TARGET = ../process_copy
OBJS = main.o pram_check.o business_cur.o process_create.o

$(TARGET): $(OBJS)
	$(CC) $(CFLAGS) -o $@ $^

%.o: %.c
	$(CC) $(CFLAGS) -c $< -o $@

.PHONY: clean

clean:
	rm -f $(OBJS) $(TARGET)
