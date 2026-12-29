CC = gcc
CFLAGS = -Wall -Wextra -pedantic -ggdb -Werror=switch

BIN = bin

SAMPLESUFFIX = -sample
HOTSUFFIX = -hot

IWYU = include-what-you-use

DAYS = $(wildcard day*)
BINS = $(patsubst %,bin/%,$(DAYS))
SAMPLES = $(addsuffix $(SAMPLESUFFIX),$(DAYS))
HOTDAYS = $(addsuffix $(HOTSUFFIX),$(DAYS))
HOTSAMPLES = $(addsuffix $(HOTSUFFIX),$(SAMPLES))

COMMON = common
COMMON_C = $(COMMON)/common.c

all: $(BINS)

all-hot:
	find $(DAYS) $(COMMON) -type f | entr -c make --no-print-directory all

run-all: $(BINS)
	@./run-all.sh

$(BIN):
	@mkdir -p $@

$(BIN)/%: %/main.c $(COMMON_C) $(COMMON)/common.h | $(BIN)
	$(CC) $(CFLAGS) $(COMMON_C) $< -o $@

$(DAYS): %: $(BIN)/%
	./$(BIN)/$@ $*/input.txt

$(SAMPLES): %$(SAMPLESUFFIX): $(BIN)/%
	./$(BIN)/$* $*/sample.txt

$(HOTDAYS): %$(HOTSUFFIX): $(BIN)/%
	find "$*" $(COMMON) -type f | entr -c make --no-print-directory $*

$(HOTSAMPLES): %$(SAMPLESUFFIX)$(HOTSUFFIX): $(BIN)/%
	find "$*" $(COMMON) -type f | entr -c make --no-print-directory $*$(SAMPLESUFFIX)

HOTBINS = $(addsuffix $(HOTSUFFIX)-build,$(DAYS))

$(HOTBINS): %-hot-build:
	find "$*" $(COMMON) -type f | entr -c make --no-print-directory bin/$*

iwyu:
	@for f in $(wildcard day*/main.c); do \
		$(IWYU) $(IWYUFLAGS) $(CFLAGS) -I$(COMMON) $$f || exit; \
	done

clean:
	@$(RM) $(BIN)/*

.PHONY: all all-hot run-all clean $(DAYS) $(SAMPLES) $(HOTDAYS) $(HOTSAMPLES)
