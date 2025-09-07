# Kernel prototype Makefile (builds simulation and example module)
.PHONY: all clean run sign_module build_mods

CC=gcc
CFLAGS=-O2 -fPIC -Wall -Wextra -I.

SIM=kernel_sim
SIM_SRC=core.c
MOD_DIR=modules
MOD_EXAMPLE=$(MOD_DIR)/example_driver.so
MOD_SRC=$(MOD_DIR)/example_driver.c

all: $(SIM) build_mods

$(SIM): $(SIM_SRC) module_api.h
	$(CC) $(CFLAGS) -ldl -lpthread -o $@ $(SIM_SRC)

build_mods: $(MOD_EXAMPLE)

$(MOD_EXAMPLE): $(MOD_SRC) module_api.h
	$(CC) $(CFLAGS) -shared -o $@ $(MOD_SRC)

sign_module:
	python3 ../scripts/sign_module.py $(MOD_EXAMPLE)

run: all
	@echo "Create resume snapshot flag to simulate fast resume:"
	@echo "  touch resume.snapshot"
	@echo "Running kernel simulation (pass optional path to snapshot file):"
	./$(SIM) ./resume.snapshot

clean:
	rm -f $(SIM)
	rm -f $(MOD_EXAMPLE)