*This project has been created as part of the 42 curriculum by ngero.*

# Description
**Minishell** is a miniature implementation of bash, my own beautiful little shell. It's rough around the edges, but imperfections are what give love hold.

# Instructions
When running `$ make`, the makefile will also initialize the libft submodule from which this project depends on. Whenever I needed a new very small functionality and I didn't know where to put it, I would shove it in libft. In any case, do not fear for the git submodule initialization.

## Building from source
Run:
```sh
$ make
```
to build the shell, it should produce an executable called `minishell`, run it with `./minishell`

~~*`./minishell` takes no arguments.*~~
Actually `./minishell` does take **one** argument. You can run minishell in non interactive mode by giving it a file to run! That's right, it means you can specify minishell in a shebang!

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

- [POSIX Bash reference](https://www.gnu.org/software/bash/manual/html_node/Bash-POSIX-Mode.html)
- A.I Was used to figure out what the hell was going on with pipes and file descriptors.

# Information

- Minishell has a hard pipe program limit of 100, it is a voluntary choice, because I did not want to malloc some more.
- Minishell has a hard argv limit of 100, it is also a voluntary limit, because I did not want to malloc (again).
- Minishell has a hard redirection limit of 20, because I thought that anyone needing more than 20 redirection was just trying to break my shell, and this is punishable by duel to the death.
- Minishell is beautiful.

The expansion also uses a state machine, which is really cool because I did not know you could have state machines in **C**. Definitely check it out.

# This project's pin of shame:

> The abstraction layer just moved somewhere else. It’s like saying “OOP killed the Cobol job market”. Now we no longer need people who code the product, we need people who build the machine that codes the product. 

- [habfranco](https://www.reddit.com/r/ClaudeCode/comments/1weyati/claude_is_killing_the_coding_job_market/#:~:text=The%20abstraction,product%2E)
