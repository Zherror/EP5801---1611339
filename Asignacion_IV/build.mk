SRC := ./src
ARENAS := $(SRC)/arenas
BUILD := ./build
BUILD_FILES := main.o arena_linear.o arena_stack.o imprimir.o func.o

main: $(BUILD_FILES)
	@mkdir -p $(BUILD)/bin
	@gcc $(BUILD)/arena_stack.o $(BUILD)/arena_linear.o $(BUILD)/func.o $(BUILD)/imprimir.o $(BUILD)/main.o -o $(BUILD)/bin/$@

main.o: $(SRC)/main.c
	@mkdir -p $(BUILD)
	@gcc -c $< -o $(BUILD)/$@

imprimir.o: $(SRC)/imprimir.asm
	@mkdir -p $(BUILD)
	@nasm -f elf64 $< -o $(BUILD)/imprimir.o

func.o: $(SRC)/func/func.c
	@mkdir -p $(BUILD)
	@gcc -c $< -o $(BUILD)/$@

%.o: $(ARENAS)/%.c
	@mkdir -p $(BUILD)
	@gcc -c $< -o $(BUILD)/$@

clean_all:
	@rm -rf $(BUILD)

clean:
	@rm -rf $(BUILD)/main*