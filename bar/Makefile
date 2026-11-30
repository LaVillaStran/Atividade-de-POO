BUILD := build
BIN   := $(BUILD)/bar_demo

.PHONY: all roda verifica limpa

all:
	cmake -S . -B $(BUILD) -DCMAKE_BUILD_TYPE=Release
	cmake --build $(BUILD)

roda: all
	./$(BIN)

verifica: all
	@test "$$(./$(BIN) | tail -n 1)" = "vivos=0" && echo "OK: a ultima linha e vivos=0"

limpa:
	rm -rf $(BUILD)
