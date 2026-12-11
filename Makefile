##
## EPITECH PROJECT, 2026
## Makefile
## File description:
## test Makefile
##

CC	=		clang

CFLAGS 	=	-I ./include

LDFLAGS  = 	-L ./lib/my/ $(LDCSFML)

LDLIBS   = 	-lmy  

LDCSFML	 = -lcsfml-graphics -lcsfml-window -lcsfml-system -lcsfml-audio 

SRC 	=	src/render.c		\

BUILD_DIR	=	build

OBJ	 = 	$(SRC:src/%.c=$(BUILD_DIR)/%.o)

NAME	 = 	my_radar

all: 	$(NAME)

$(NAME):	$(OBJ)
	$(CC) -o $(NAME) $(OBJ) $(LDFLAGS)

$(BUILD_DIR)/%.o:	src/%.c
	@mkdir -p $(dir $@)
	$(CC) -c $< -o $@ $(CFLAGS)

coding_style_check: 	CC = epiclang
coding_style_check:		CFLAGS += -Wall -Wextra -Werror
coding_style_check:		fclean $(OBJ)
	$(CC) -o $(NAME) $(OBJ) $(LDFLAGS)

debug:		CFLAGS += -g
debug:		$(OBJ)
	$(CC) -o $(NAME) $(OBJ) $(LDFLAGS)

valgrind: $(OBJ) $(NAME)
	valgrind --leak-check=full ./$(NAME) 2>val

clean:
	rm -rf $(BUILD_DIR)

fclean: clean
	rm -f $(NAME)
	rm -f ./$(NAME)

re: 	fclean all

unit_tests: $(OBJ) $(NAME) unit_tests
	clang -o unit_tests $(SRC) tests/test.c $(CFLAGS) $(LDFLAGS) $(LDLIBS) --coverage -lcriterion

tests_run: $(OBJ) $(NAME) unit_tests
	./unit_tests

gcov:	
	make clean
	make tests_run
	gcovr --gcov-executable "llvm-cov gcov" --exclude tests/