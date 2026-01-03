MAKEFLAGS += --no-print-directory
GHDIR = $(CURRENT_DIR)/gh
REPO = git@github.com:CapitaineChaos/libft.git
# Dossiers
CURRENT_DIR     = $(shell pwd)
PARENT_DIR      = $(shell dirname $(shell pwd))
TEST_DIR		:= $(CURRENT_DIR)/mytests
UNITY_DIR 		:= $(TEST_DIR)/unity
UNITY_SRC 		:= $(UNITY_DIR)/unity.c
LIBFT           = src
LIBFT_DIR       = $(CURRENT_DIR)/$(LIBFT)
LIB = $(LIBFT_DIR)/libft.a

# Variables de compilation
CC := cc
BSD = -lbsd
CFLAGS := -Wall -Wextra -pedantic -fmacro-prefix-map=$(CURRENT_DIR)=
EXFLAGS := $(CFLAGS) -g3 -O0
LDFLAGS :=

# Niveaux d'ASan
ASAN_LEVELS := a1 a2 a3
ASAN_FLAGS_a1 := -fsanitize=address
ASAN_FLAGS_a2 := $(ASAN_FLAGS_a1) -fsanitize=undefined -fsanitize=leak
ASAN_FLAGS_a3 := $(ASAN_FLAGS_a2) -fno-omit-frame-pointer -fstack-protector-strong

# Niveaux de Valgrind
VALGRIND_LEVELS := v1 v2 v3
VALGRIND_OPTS_v1 := -s --leak-check=full
VALGRIND_OPTS_v2 := $(VALGRIND_OPTS_v1) --track-origins=yes
VALGRIND_OPTS_v3 := $(VALGRIND_OPTS_v2) --show-leak-kinds=all --fair-sched=yes


# Déclarer les cibles phony
.PHONY: help clean a1 a2 a3 v1 v2 v3 default

# Règles par défaut
help:
	@echo "Usage :"
	@echo "  make testrule           # Compile et exécute 'testrule' sans ASan ni Valgrind"
	@echo "  make testrule a1        # Compile et exécute 'testrule' avec ASan niveau 1"
	@echo "  make testrule a2        # Compile et exécute 'testrule' avec ASan niveau 2"
	@echo "  make testrule a3        # Compile et exécute 'testrule' avec ASan niveau 3"
	@echo "  make testrule v1        # Compile et exécute 'testrule' avec Valgrind niveau 1"
	@echo "  make testrule v2        # Compile et exécute 'testrule' avec Valgrind niveau 2"
	@echo "  make testrule v3        # Compile et exécute 'testrule' avec Valgrind niveau 3"



# Compilation de la libft
makeft_00:
	make -s -C $(LIBFT_DIR) debug_00
makeft_a1:
	make -s -C $(LIBFT_DIR) debug_a1
makeft_a2:
	make -s -C $(LIBFT_DIR) debug_a2
makeft_a3:
	make -s -C $(LIBFT_DIR) debug_a3


# Règle pour les niveaux d'ASan et de Valgrind
a1 a2 a3:
	@echo "\n\n====== [OK] Test ASan fini ! ======\n"

v1 v2 v3:
	@echo "\n\n====== [OK] Test Valgrind fini ! ======\n"

gdb:
	@echo "\n\n====== GDB [END] ======\n"

k:
	@echo "\n\n====== Keep [OK] ======\n"

run_valgrind:
	$(MAKE) -s makeft_00
	@$(CC) $(EXFLAGS) $(EXFL) $(addprefix $(TEST_DIR)/, $(TEST_FILES)) $(EXFILES) $(LIB) -o $(TEST_DIR)/$(OUT)
	$(eval VALGRIND_OPTS := $(VALGRIND_OPTS_$(LEVEL)))
#	@echo "Exécution avec Valgrind niveau $(LEVEL)"
	@valgrind $(VALGRIND_OPTS) $(TEST_DIR)/$(OUT)
	@rm -f $(TEST_DIR)/$(OUT)

run_asan:
	$(eval ASAN_FLAGS := $(ASAN_FLAGS_$(LEVEL)))
	@$(MAKE) -s makeft_$(LEVEL)
	@$(CC) $(EXFLAGS) $(EXFL) $(ASAN_FLAGS) $(addprefix $(TEST_DIR)/, $(TEST_FILES)) $(EXFILES) $(LIB) -o $(TEST_DIR)/$(OUT)
#	@echo "Exécution avec ASan niveau $(LEVEL)"
	@$(TEST_DIR)/$(OUT)
	@rm -f $(TEST_DIR)/$(OUT)

run_classic:
	$(MAKE) -s makeft_00
	@$(CC) $(CFLAGS) $(EXFL) $(addprefix $(TEST_DIR)/, $(TEST_FILES)) $(EXFILES) $(LIB) -o $(TEST_DIR)/$(OUT)
#	@echo "Exécution de $(OUT) sans ASan ni Valgrind"
	@$(TEST_DIR)/$(OUT)
ifneq ($(KEEP),k)
	@echo "Remove !"
	@rm -f $(TEST_DIR)/$(OUT)
endif

run_gdb:
	@$(MAKE) -s makeft_a1
	@$(CC) $(EXFLAGS) $(EXFL) $(addprefix $(TEST_DIR)/, $(TEST_FILES)) $(EXFILES) $(LIB) -o $(TEST_DIR)/$(OUT)
	gdb $(VALGRIND_OPTS) $(TEST_DIR)/$(OUT)
	@rm -f $(TEST_DIR)/$(OUT)

check:
ifeq ($(filter a1 a2 a3,$(ARG)), $(ARG))
	@echo "Lancement des tests ASan $(ARG)"
	$(MAKE) run_asan \
		TEST_FILES=$(TEST_FILES) \
		OUT=$(OUT) \
		LEVEL=$(ARG) \
		EXFILES=$(EXFILES) \
		EXFL=$(EXFL)
else ifeq ($(filter v1 v2 v3,$(ARG)), $(ARG))
	@echo "Lancement des tests Valgrind $(ARG)"
	$(MAKE) run_valgrind \
		TEST_FILES=$(TEST_FILES) \
		OUT=$(OUT) \
		LEVEL=$(ARG) \
		EXFILES=$(EXFILES) \
		EXFL=$(EXFL)
else ifeq ($(ARG),gdb)
	@echo "Lancement des tests avec GDB $(ARG)"
	$(MAKE) run_gdb \
		TEST_FILES=$(TEST_FILES) \
		OUT=$(OUT) \
		LEVEL=$(ARG) \
		EXFILES=$(EXFILES) \
		EXFL=$(EXFL)
else
	@echo "Action par défaut"
	$(MAKE) run_classic \
		TEST_FILES=$(TEST_FILES) \
		OUT=$(OUT) \
		EXFILES=$(EXFILES) \
		KEEP=$(ARG) \
		EXFL=$(EXFL)
endif

test_chr:
	@echo "Lancement des tests chr..."
	@$(MAKE) check \
		ARG=$(word 2, $(MAKECMDGOALS)) \
		OUT=test_chr \
		TEST_FILES="test_chr.c"


test_to:
	@echo "Lancement des tests to..."
	@$(MAKE) check \
		ARG=$(word 2, $(MAKECMDGOALS)) \
		OUT=test_to \
		TEST_FILES="test_to.c"

test_strl:
	@echo "Lancement des tests strl..."
	@$(MAKE) check \
		ARG=$(word 2, $(MAKECMDGOALS)) \
		OUT=test_strl \
		EXFL=$(BSD) \
		TEST_FILES="test_strl.c" \
		EXFILES=$(UNITY_SRC)

test:
	@echo $(OBJS_FILES)

%.c:
	@# Cette règle explicite empêche 'No rule to make target' sur les fichiers .c

# Nettoyage
clean:
	@rm -rf *.o
	@make -s -C $(LIBFT_DIR) clean
	@echo "Nettoyage terminé."

fclean:
	@rm -rf *.o
	@make -s -C $(LIBFT_DIR) fclean
	@echo "Nettoyage complet terminé."

# git


.PHONY: syncGHup syncGHdl sync42up 42upload 42download
syncGHup:
	rsync -a --exclude='.git' --exclude='*.a' --exclude='*.o' --delete $(LIBFT_DIR)/ $(GHDIR)/$(notdir $(LIBFT_DIR))/
	rsync -a --exclude='*.a' --exclude='*.o' --delete $(TEST_DIR)/ $(GHDIR)/$(notdir $(TEST_DIR))/
	rsync -a $(CURRENT_DIR)/Makefile $(GHDIR)/
	git -C $(GHDIR) add .
	git -C $(GHDIR) commit --allow-empty-message --no-edit
	git -C $(GHDIR) push

syncGHdl:
	git -C $(GHDIR) pull
	rsync -a --exclude='.git' --delete $(GHDIR)/$(notdir $(LIBFT_DIR))/ $(LIBFT_DIR)/
	rsync -a --delete $(GHDIR)/$(notdir $(TEST_DIR))/ $(TEST_DIR)/
	rsync -a $(GHDIR)/Makefile $(CURRENT_DIR)/

sync42up:
	git -C $(LIBFT_DIR) add .
	git -C $(LIBFT_DIR) commit -m "Commit from my Makefile O_o"
	git -C $(LIBFT_DIR) push

42upload:	syncGHup sync42up
42download: syncGHdl

