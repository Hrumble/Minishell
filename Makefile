CC = cc
INCLUDES = -Iinclude -I./lib/libft/include/ -I./src/internal/

# REMOVE THE FOLLOWING LINE
# INCLUDES += -I./src/.debug/

CFLAGS = -Wall -Wextra -Werror

SRC_DIR = ./src/
LIB_DIR = ./lib/
LDFLAGS = -L./lib/libft
LDLIBS = -lft -lreadline

OBJECTS = $(addprefix $(SRC_DIR), \
		  main.o minishell.o terminal.o user_input.o expand.o expand_utils.o \
		  expand_utils2.o environment.o environment_utils.o environment_utils2.o expansion_states.o \
		  bit_utils.o file_utils.o exit_status.o utils.o signal_utils.o \
		  utils2.o declare_var.o \
		  ) $(addprefix $(SRC_DIR)builtins/, \
		  echo.o exit.o cd.o which.o env.o export.o unset.o pwd.o \
		  ) $(addprefix $(SRC_DIR)lexer/, \
		  lexer.o token.o lexer_attr.o lexer_utils.o \
		  ) $(addprefix $(SRC_DIR)parser/, \
		  parser.o parser_utils.o parser_attr.o parse_ast.o ast_nodes.o ast_free.o \
		  ) $(addprefix $(SRC_DIR)executor/, \
		  executor.o executor_utils.o binary.o redir_utils.o pipeline.o heredoc.o pipeline_utils.o \
		  ) $(addprefix $(SRC_DIR)arena/, \
		  arena.o arena_utils.o \
		  )
DEBUGOBJECTS = $(addprefix $(SRC_DIR).debug/, \
		print_utils.o enum_utils.o \
		)
TESTOBJECTS = $(addprefix $(SRC_DIR).test/, \
			  main.o \
			  ) \
			  $(filter-out $(SRC_DIR)main.o, $(OBJECTS))
NAME = minishell

all: libs $(NAME)

debug: CFLAGS += -g3 -fsanitize=undefined,address -fno-omit-frame-pointer
debug: libs-debug $(OBJECTS)
	$(CC) $(CFLAGS) $(INCLUDES) $(OBJECTS) \
		$(LDFLAGS) $(LDLIBS) -o $(NAME)

$(NAME): $(OBJECTS)
	$(CC) $(CFLAGS) $(INCLUDES) $(OBJECTS) \
		$(LDFLAGS) $(LDLIBS) -o $(NAME)

%.o: %.c
	$(CC) -c $(CFLAGS) $(INCLUDES) $< -o $@

libs-debug:
	$(MAKE) -C $(LIB_DIR) debug

libs:
	@if [ ! -f $(LIB_DIR)/.git ]; then \
		git submodule update --init --recursive; \
	fi
	$(MAKE) -C $(LIB_DIR)

clean:
	$(MAKE) -C $(LIB_DIR) clean
	rm -rf $(OBJECTS)

fclean: clean
	$(MAKE) -C $(LIB_DIR) fclean
	rm -rf $(NAME)

re: fclean all

.PHONY: all libs clean fclean re libs-debug
