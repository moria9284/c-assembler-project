CC      = gcc
CFLAGS  = -g -ansi -pedantic -Wall
TARGET  = assembler


AS ?= file.as

OBJS = main.o pre_assembler.o first_pass.o second_pass.o
HDRS = pre_assembler.h first_pass.h second_pass.h

$(TARGET): $(OBJS)
	$(CC) $(CFLAGS) $(OBJS) -o $(TARGET)

main.o: main.c $(HDRS)
	$(CC) $(CFLAGS) -c main.c -o main.o

pre_assembler.o: pre_assembler.c pre_assembler.h
	$(CC) $(CFLAGS) -c pre_assembler.c -o pre_assembler.o

first_pass.o: first_pass.c first_pass.h
	$(CC) $(CFLAGS) -c first_pass.c -o first_pass.o

second_pass.o: second_pass.c second_pass.h first_pass.h
	$(CC) $(CFLAGS) -c second_pass.c -o second_pass.o


run: $(TARGET)
	./$(TARGET) $(AS)

clean:
	rm -f $(TARGET) *.o *.am *.ob *.ent *.ext
