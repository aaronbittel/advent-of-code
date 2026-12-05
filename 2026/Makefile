CC = gcc
CFLAGS = -Wall -Wextra -pedantic -fanalyzer -ggdb

BIN = bin

SAMPLESUFFIX = -sample
HOTSUFFIX = -hot

DAYS = $(wildcard day*)
BINS = $(patsubst %,bin/%,$(DAYS))
SAMPLES = $(addsuffix $(SAMPLESUFFIX),$(DAYS))
HOTDAYS = $(addsuffix $(HOTSUFFIX),$(DAYS))
HOTSAMPLES = $(addsuffix $(HOTSUFFIX),$(SAMPLES))

all: $(BINS)

$(BIN):
	@mkdir -p %@

$(BIN)/%: %/main.c bin
	$(CC) $(CFLAGS) $< -o $@

$(DAYS): %: $(BIN)/%
	./$(BIN)/$@ $*/input.txt

$(SAMPLES): %$(SAMPLESUFFIX): $(BIN)/%
	./$(BIN)/$* $*/sample.txt

$(HOTDAYS): %$(HOTSUFFIX): $(BIN)/%
	find "$*" -type f | entr -c make --no-print-directory $*

$(HOTSAMPLES): %$(SAMPLESUFFIX)$(HOTSUFFIX): $(BIN)/%
	find "$*" -type f | entr -c make --no-print-directory $*$(SAMPLESUFFIX)

clean:
	@$(RM) $(BIN)/*

.PHONY: all clean $(DAYS) $(SAMPLES) $(HOTDAYS) $(HOTSAMPLES)
