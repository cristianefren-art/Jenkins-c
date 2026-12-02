CC      = gcc
CFLAGS  = -Wall -Wextra -O2 -pthread
TARGET  = trabajo_procesos
SRC     = TrabajoProcesos.c

all: $(TARGET)

$(TARGET): $(SRC)
	$(CC) $(CFLAGS) -o $@ $<

clean:
	rm -f $(TARGET)

.PHONY: all clean
