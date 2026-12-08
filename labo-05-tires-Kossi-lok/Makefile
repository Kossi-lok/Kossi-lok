CSRCS=$(wildcard *.c)
COBJS=$(patsubst %.c,%.o,$(CSRCS))
EXEC=tire

CFLAGS=-std=c99 -g -Wall -pedantic
LDFLAGS=-lm

all: $(EXEC)

ifeq (, $(shell which colordiff))
DIFF=diff
else
DIFF=colordiff
endif

lib: lib$(EXEC).so

lib$(EXEC).so: $(CSRCS)
	$(CC) -shared -o $@ $^ -fPIC

format: $(CSRCS)
	clang-format $< | $(DIFF) $< -

%: %.c
	@echo -e '\e[1;34mCompilation...\e[m'
	$(CC) $(CFLAGS) $? -o $@ $(LDFLAGS)

test: $(EXEC)
	@echo -e '\e[1;34mRun tests...\e[m'
	baygon ./$<

clean:
	@echo -e '\e[1;34mCleaning...\e[m'
	$(RM) $(EXEC) *.o a.out lib$(EXEC).so

.PHONY: test all format build lib
