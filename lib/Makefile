all: init-submodules
	$(MAKE) -C ./libft/

debug: init-submodules
	$(MAKE) -C ./libft/ debug

clean:
	$(MAKE) -C ./libft/ clean

fclean:
	$(MAKE) -C ./libft/ fclean

re: fclean all

init-submodules:
	@if [ ! -f ./libft/.git ]; then \
		git submodule update --init --recursive; \
	fi

