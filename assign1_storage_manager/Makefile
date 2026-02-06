CC = gcc
CFLAGS = -Wall -g

TARGET = test_assign1
OBJS = dberror.o storage_mgr.o test_assign1_1.o

all: $(TARGET)

$(TARGET): $(OBJS)
	$(CC) $(CFLAGS) -o $(TARGET) $(OBJS)

dberror.o: dberror.c dberror.h
	$(CC) $(CFLAGS) -c dberror.c

storage_mgr.o: storage_mgr.c storage_mgr.h dberror.h
	$(CC) $(CFLAGS) -c storage_mgr.c

test_assign1_1.o: test_assign1_1.c storage_mgr.h test_helper.h
	$(CC) $(CFLAGS) -c test_assign1_1.c

clean:
	rm -f *.o $(TARGET)

