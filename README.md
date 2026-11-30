*This project has been created as part of the 42 curriculum by ngero.*

# Description
**Minishell** is a miniature implementation of bash, my own beautiful little shell. It's rough around the edges, but imperfections are what give love hold.

# Instructions
*After pulling this git repository, ensure you run `git submodule init` as this repo also depends on the libft library.*

## Building from source
Run:
```sh
$ make
```
to build the shell, it should produce an executable called `minishell`, run it with `./minishell`

*`./minishell` takes no arguments.*

## Cleaning
To clean the build artefacts run
```sh
$ make clean
```

And to also remove the executable
```sh
$ make fclean
```

# Resources

- (POSIX Bash reference)[https://www.gnu.org/software/bash/manual/html_node/Bash-POSIX-Mode.html]
- A.I Was used to figure out what the hell was going on with pipes and file descriptors.

# Information

- Minishell has a hard pipe program limit of 100, it is a voluntary choice, because I did not want to malloc some more.
- Minishell has a hard argv limit of 100, it is also a voluntary limit, because I did not want to malloc (again).
- Minishell has a hard redirection limit of 20, because I thought that anyone needing more than 20 redirection was just trying to break my shell, and this is punishable by duel to the death.
- Minishell does not handle expansions within environment variables, because I did not want to handle that.
- Minishell is beautiful.

The expansion also uses a state machine, which is really cool because I did not know you could have state machines in **C**. Definitely check it out.
