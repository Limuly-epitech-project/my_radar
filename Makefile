##
## EPITECH PROJECT, 2026
## Makefile
## File description:
## test Makefile
##

CC	=		clang

CFLAGS 	=	-I ./include

LDFLAGS  = 	$(LDCSFML)

LDCSFML	 = -lcsfml-graphics -lcsfml-window -lcsfml-system -lcsfml-audio -lm

SRC 	=	src/main.c 			\
			src/parse.c			\
			src/open_file.c 	\
			src/render.c		\
			src/plane.c         \
			src/tower.c 		\
			src/create_asset.c	\
			src/manage_clock.c  \
			src/manage_frame.c  \
			src/manage_window.c \
			lib/my_strcsnp.c	\
			lib/my_strsnp.c		\

TEST_SRC	=	

BUILD_DIR	=	build

OBJ	 = 	$(SRC:src/%.c=$(BUILD_DIR)/%.o)

NAME	 = 	my_radar

all: 	$(NAME) banner

$(NAME):	$(OBJ)
	@$(CC) -o $(NAME) $(OBJ) $(LDFLAGS) $(CFLAGS)
	@echo -e '\033[1;34m'======================='\033[0m'
	@echo '\033[1;32m'[ok] '\033[1;35m'Linking $@ complete'\033[0m'
	@echo -e '\033[1;34m'======================='\033[0m'

$(BUILD_DIR)/%.o:	src/%.c
	@mkdir -p $(dir $@)
	@echo -e '\033[1;34m'======================='\033[0m'
	@echo '\033[1;32m'[ok] '\033[1;35m'Compiling $<'\033[0m'
	@echo -e '\033[1;34m'======================='\033[0m'
	@$(CC) -c $< -o $@ $(CFLAGS)

coding_style_check: 	CC = epiclang
coding_style_check:		CFLAGS += -Wall -Wextra -Werror
coding_style_check:		fclean $(OBJ)
	@$(CC) -o $(NAME) $(OBJ) $(LDFLAGS) $(CFLAGS)
	@echo -e '\033[1;34m'======================='\033[0m'
	@echo -e '\033[1;35m'check complete'\033[0m'
	@echo -e '\033[1;34m'======================='\033[0m'

coding_style_check2: 	CC = epiclang
coding_style_check2:	fclean $(OBJ)
	@$(CC) -o $(NAME) $(OBJ) $(LDFLAGS) $(CFLAGS)
	@echo -e '\033[1;34m'======================='\033[0m'
	@echo -e '\033[1;35m'check complete'\033[0m'
	@echo -e '\033[1;34m'======================='\033[0m'

debug:		CFLAGS += -g
debug:		$(OBJ)
	$(CC) -o $(NAME) $(OBJ) $(LDFLAGS) $(CFLAGS)
	@echo -e '\033[1;34m'======================='\033[0m'
	@echo -e '\033[1;35m'debug complete'\033[0m'
	@echo -e '\033[1;34m'======================='\033[0m'

sudo:		fclean all
	@sudo chown root $(NAME)
	@sudo chmod +s $(NAME)
	@echo -e '\033[1;34m'======================='\033[0m'
	@echo -e '\033[1;35m'upgrade to sudo complete'\033[0m'
	@echo -e '\033[1;34m'======================='\033[0m'

clean:
	@rm -rf $(BUILD_DIR)
	@rm -f *.gcda *.gcno*
	@rm -f ./unit_tests
	@echo -e '\033[1;34m'======================='\033[0m'
	@echo -e '\033[1;35m'clean complete'\033[0m'
	@echo -e '\033[1;34m'======================='\033[0m'

fclean: clean
	@rm -f $(NAME)
	@rm -f ./$(NAME)
	@echo -e '\033[1;34m'======================='\033[0m'
	@echo -e '\033[1;35m'fclean complete'\033[0m'
	@echo -e '\033[1;34m'======================='\033[0m'

re: 	fclean all

functional_test:	
	@./tests/Error_test_all.sh
	@echo ""
	@echo ""
	@echo -e '\033[1;34m'======================='\033[0m'
	@echo -e '\033[1;35m'test complete'\033[0m'
	@echo -e '\033[1;34m'======================='\033[0m'

unit_tests: $(OBJ) $(NAME)
	@clang -o unit_tests $(TEST_SRC) tests/test.c $(CFLAGS) $(LDFLAGS) --coverage -lcriterion
	@echo -e '\033[1;34m'======================='\033[0m'
	@echo -e '\033[1;35m'test are ready to go'\033[0m'
	@echo -e '\033[1;34m'======================='\033[0m'

tests_run: $(OBJ) $(NAME) unit_tests
	@./unit_tests
	@echo -e '\033[1;34m'======================='\033[0m'
	@echo -e '\033[1;35m'test complete'\033[0m'
	@echo -e '\033[1;34m'======================='\033[0m'

gcov:	
	@make clean
	@make tests_run
	@gcovr --gcov-executable "llvm-cov gcov" --exclude tests/

valgrind: $(OBJ) $(NAME)
	@echo -e '\033[1;34m'======================='\033[0m'
	@echo '\033[1;35m'Seaching for something ?'\033[0m'
	@echo -e '\033[1;34m'======================='\033[0m'
	@valgrind --leak-check=full ./$(NAME) 2> val

valgrind_terminal: $(OBJ) $(NAME)
	@echo -e '\033[1;34m'======================='\033[0m'
	@echo '\033[1;35m'Seaching for something ?'\033[0m'
	@echo -e '\033[1;34m'======================='\033[0m'
	@valgrind --leak-check=full ./$(NAME) scripts/random.rdr

banner:
	@printf '\033[1;35m'
	@printf '⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⣀⣠⣤⣤⡄⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀ \n'
	@printf '⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⢀⣤⣶⣿⣿⣿⣿⡿⠁⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀\n'
	@printf '⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⣠⣾⣿⣿⣿⣿⣿⣿⣿⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀\n'
	@printf '⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⢀⣾⣿⣿⣿⣿⣿⣿⣿⣿⣷⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀\n'
	@printf '⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⢠⣿⣿⣿⣿⣿⣿⣿⣿⣿⡿⡹⣆⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀\n'
	@printf '⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⣿⣿⣿⣿⣿⣿⣿⣿⣿⣿⢳⣱⣛⣦⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀\n'
	@printf '⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⢸⣿⣿⣿⣿⣿⣫⣿⣿⢟⣿⣿⣿⣿⣿⣧⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀\n'
	@printf '⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⣾⢿⣿⣩⡿⣿⣿⢟⣥⣿⣿⣿⣿⣿⣿⣿⣧⡀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀\n'
	@printf '⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⢀⣿⣿⣿⡟⠀⠈⠀⢛⢟⣯⣿⣿⣿⣿⣿⣿⣿⣿⣆⣀⣀⣀⣤⣤⣤⣤⣤⣤⣤⣤⣀⣀⣀⣀⠀⠀⠀⠀⠀⠀\n'
	@printf '⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⣠⣤⣴⣾⣿⡟⣛⣥⣾⣿⣿⣶⣯⣿⣿⣿⣿⣿⣿⣿⣿⣿⣿⣿⣿⣿⣿⣿⣿⣿⣿⣿⣿⣿⣿⣿⣿⣿⣿⣿⡆⠀⠀⠀\n'
	@printf '⠀⠀⠀⠀⠀⠀⠀⠀⠀⣸⠯⣼⣷⣿⣿⣿⣾⠟⡹⢽⣿⣿⣷⣿⣿⣿⣿⣿⣿⣿⣿⣿⣿⣿⣿⣿⣿⣿⣿⣿⣿⣿⣿⣿⣿⣿⣿⣿⣿⡿⠃⠀⠀⠀\n'
	@printf '⠀⠀⠀⠀⠀⠀⠀⠀⣾⣽⢿⣿⡿⣿⣾⣵⣿⣼⣿⣎⣿⣧⣿⣾⣿⣿⣿⣿⣿⣿⣿⣿⣿⣿⣿⣿⣿⣿⣿⣿⣿⣿⣿⣿⣿⣿⡿⠟⠋⠀⠀⠀⠀⠀\n'
	@printf '⠀⠀⠀⠀⠀⢀⣠⣾⣟⣾⣿⣷⣹⣿⡳⣆⠿⣿⡿⠛⡴⣚⣿⣿⣿⣿⣿⣿⣿⣿⣿⣿⣿⣿⣿⣿⣿⣿⣿⣿⣿⣿⡿⠟⠋⠁⠀⠀⠀⠀⠀⠀⠀⠀\n'
	@printf '⠀⠀⠀⢀⣴⣿⣿⣿⣿⣿⣿⣿⣿⣷⣿⣽⣶⢯⣷⣝⣶⣻⣞⣿⣿⣿⣿⣿⣿⣿⣿⣿⣿⣿⣿⣿⣿⣿⣿⠟⠋⠁⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀\n'
	@printf '⠀⠀⣠⣿⣿⣿⣿⣿⣿⣿⣿⣿⡿⡟⣿⣿⣿⣿⣿⣿⣿⣿⣿⣿⣿⣿⣿⣿⣿⣿⣿⣿⣿⣿⣿⣿⢟⡫⢽⡇⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀\n'
	@printf '⠀⢀⣿⣿⣿⣿⣿⣿⣿⣿⡛⠿⠗⠻⠻⣿⣿⣿⣿⣿⣿⣿⣿⣿⣿⣿⣿⣿⣿⣿⣿⣿⡿⣟⣹⡧⢎⣵⠋⣧⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀\n'
	@printf '⠀⠘⣿⣿⣿⣿⣿⣿⣿⣿⣿⡄⣠⣶⣶⣾⣿⣿⣿⣿⣿⣿⣿⣿⣿⣿⣿⣿⣿⡿⣿⠹⣗⠼⣸⣟⡼⠚⡇⢹⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀\n'
	@printf '⠀⠀⣙⣿⣿⣿⣿⣿⣿⣿⣿⢿⣿⣿⣿⣿⣿⣿⣿⣿⣿⣿⣿⣿⣿⣿⡿⢟⡩⣒⣹⣗⣿⢣⢽⣏⠀⠀⢿⠸⣇⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀\n'
	@printf '⠀⢰⡿⠽⣿⣿⣿⣿⣿⣿⣷⣿⣿⣿⣿⣿⣿⣿⣿⣿⣿⡿⠿⠻⣏⣿⡳⣎⣷⡰⣌⣿⣿⠉⢸⡟⣧⠀⢸⡇⠹⣆⣀⣠⣄⠀⠀⠀⠀⠀⠀⠀⠀⠀\n'
	@printf '⠀⢸⡄⠀⣸⠿⡄⠈⠉⠛⠛⠛⣿⠿⣿⠿⢿⢻⡟⢿⡷⠞⠃⠀⠈⠉⠙⠛⠻⠿⠛⠉⣼⠀⣿⡿⢻⣷⡼⠟⠛⠉⠁⢰⣏⣀⡀⠀⠀⠀⠀⠀⠀⠀\n'
	@printf '⠀⠀⡿⡟⢫⣤⣌⣢⠀⠀⠀⣴⣃⣴⡗⣺⠈⢧⣝⣦⣤⣀⣀⣀⣀⣀⣀⣀⣤⣤⣶⣛⡟⣼⡿⠛⠋⠁⠀⠀⠀⠀⠀⢸⡧⠿⠁⠀⠀⠀⠀⠀⠀⠀\n'
	@printf '⠀⠀⠳⠟⠀⠙⢺⠏⠀⠀⠈⢩⡿⠀⣿⣽⣧⣀⣿⣿⣷⠋⢉⣹⡿⠛⠻⣽⣧⣤⣤⠟⠋⠁⠀⠀⠀⠀⠀⣀⣀⣀⣠⣼⡧⡤⢤⣤⡄⠀⠀⠀⠀⠀\n'
	@printf '⠀⠀⠀⠀⢸⠏⠉⠉⠉⠉⠉⠙⠛⠓⠻⠿⣟⠉⠉⢻⣎⣷⣿⣿⣵⣾⣷⣿⡿⠋⠀⣀⣠⠤⠖⠒⠚⠉⠉⠁⠀⠀⠀⠀⠀⠀⠀⠀⣇⠀⠀⠀⠀⠀\n'
	@printf '⠀⠀⠀⠀⣸⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠈⠙⠓⠚⠛⠿⣿⣿⣽⣧⣾⣏⠤⠒⠋⢁⣀⠠⠄⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠸⡄⠀⠀⠀⠀\n'
	@printf '⠀⠀⠀⣰⠃⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠠⢄⡀⠙⢻⣿⠋⠀⠤⠒⠉⠁⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠙⣆⠀⠀⠀\n'
	@printf '⠀⣀⣼⣁⣀⣀⣀⣀⣀⣀⣀⣀⣀⣀⣀⣀⣀⣀⣀⣀⣀⣀⣀⣠⣶⣻⣶⣤⣀⣀⣀⣀⣀⣀⣀⣀⣀⣀⣀⣀⣀⣀⣀⣀⣀⣀⣀⣀⣀⣀⣈⣳⣄⠀\n'
	@printf '⠘⠓⠲⠓⠛⠛⠛⠞⠲⠓⠞⠲⠳⠚⠳⠛⠛⠛⠛⠛⠛⠛⠛⠳⠞⠳⠞⠳⠛⠟⠻⠳⠛⠶⠳⠖⠞⠶⠲⠳⠖⠞⠶⠛⠞⠻⠞⠻⠛⠟⠳⠳⠛⠃\n'
	@printf '  /\_/\  \n'
	@printf ' ( o.o ) \n'
	@printf '  > ^ <  \n'
	@printf '\033[0m'