BUILD := build
BIN   := $(BUILD)/bar_demo
GUI   ?= ON

.PHONY: all roda janela verifica limpa

all:
	cmake -S . -B $(BUILD) -DCMAKE_BUILD_TYPE=Release -DBUILD_GUI=$(GUI)
	cmake --build $(BUILD)

roda: all
	./$(BIN)

janela: all
	./$(BUILD)/bar_gui

verifica: all
	ctest --test-dir $(BUILD) --output-on-failure

limpa:
	rm -rf $(BUILD)
