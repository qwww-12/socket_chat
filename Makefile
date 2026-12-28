CC := gcc

SSRC := server.c
CSRC := client.c
OSRC := other.c

COBJ := client.o
SOBJ := server.o
OOBJ := other.o

SBIN := server
CBIN := client
OBIN := other

all: $(SOBJ) $(COBJ) $(OOBJ)
	$(CC) $(SOBJ) -o $(SBIN)
	$(CC) $(COBJ) -o $(CBIN)
	$(CC) $(OOBJ) -o $(OBIN)
	$(MAKE) clean

%.o: %.c
	$(CC) $< -c -o $@

clean:
	rm -f $(SOBJ) $(COBJ) $(OOBJ)

fclean: clean
	rm -f $(SBIN) $(CBIN) $(OBIN)

re: fclean all
