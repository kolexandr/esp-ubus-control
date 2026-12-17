CC := gcc # for development machine
TARGET := esp_control

SRC_FILES := $(wildcard *.c)
OBJ_FILES := $(SRC_FILES:.c=.o)
CFLAGS += -I. -Wall -Wextra
LD_LIBS += -lserialport -ljson-c -lubox -lblobmsg_json -lubus

.PHONY : all clean

all : $(TARGET)

$(TARGET) : $(OBJ_FILES)
	$(CC) $(CFLAGS) $^ $(LD_LIBS) -o $@

$(OBJ_FILES) : %.o : %.c
	$(CC) $(CFLAGS) -c $<  -o $@

clean :
	rm -f $(TARGET) $(OBJ_FILES)
# OBJ_FILES are for dev
