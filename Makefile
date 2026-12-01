BUILD_DIR := build
BIN := $(BUILD_DIR)/pesca_app

.PHONY: all roda verifica limpa

all:
	cmake -S . -B $(BUILD_DIR)
	cmake --build $(BUILD_DIR)

roda: all
	./$(BIN)  verifica: all @saida=$$(./$(BIN)); \ printf '\%s\n' "$$saida"; \
	ultima=$$(printf '\%s\n' "$$saida" | tail -n 1); \
	test "$$ultima" = "vivos=0" \vert{}\vert{} { echo "FALHA NO PORTAO: ultima linha foi '$$ultima' (esperado 'vivos=0')" >&2; exit 1; }

limpa:
	rm -rf $(BUILD_DIR)