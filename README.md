# Starting the shell

In Unix, the shell is a program that interprets commands and acts as an intermediary between the user and the inner workings
of the operating system [1].

Invoke the shell by compiling and running the executable (make && ./myshell). This will show a prompt on the screen where
commands (listed below) can be entered.

# Commands

- `cd [directory]`: Change the current working directory (CWD) to 'directory'. All commands will be executed relative to the CWD.
  If no directory is given, the CWD is printed.
- `clr`: Clear the previously printed content from the screen, showing only the shell prompt.
- `dir [directory]`: List the files/directories in 'directory', or the content of the CWD if no directory is given.
- `environ`: Print the current environment variables, line by line in a NAME=VALUE format.
- `echo [...args]`: Print each of the 'args', separated by a space.
- `help`: Display this message.
- `pause`: Pauses operation of the shell until 'Enter' is pressed.
- `quit`: Quits the shell.

All other commands (aka external commands) will be run as child processes. For example, entering 'ls' will
run your system's ls command as a child process (explained in Processes), and its output will be printed.

# Environment

Environment variables are a way of passing information from the shell to programs when you run them.
Programs look "in the environment" for particular variables and if they are found will use the values stored.
Some are set by the system, others by you, yet others by the shell, or any program that loads another program [2].

This shell makes use of environment variables, namely 'shell' which holds the full path to the shell executable,
and 'parent' which is set only on child processes run by the shell. This concept is further explained in Processes below.
To list the environment variables, run the 'environ' command.

# Redirection

In typical Unix installations, commands are entered at the keyboard and output resulting from these commands is displayed
on the computer screen. Thus, input (by default) comes from the terminal and the resulting output (stream) is displayed
on (or directed to) the monitor. Commands typically get their input from a source referred to as standard input (stdin)
and typically display their output to a destination referred to as standard output (stdout) [3].

Input/Output (I/O) redirection involves changing where input is read from, and output printed to, from the usual I/O
streams to specific files. For instance, if I have a program 'printlines' which simply reads and prints everything from stdin,
I can redirect its I/O as follows:

```
@> printlines < input.txt > output.txt
```

where input.txt and output.txt are files in the CWD. The shell will make it so printlines reads its input from 'input.txt',
and prints its output to the output.txt file.

The redirection symbols are: - command < file: Redirect the input of 'command' to be the contents of 'file'. - command > file: Redirect the output of 'command' to be written to 'file'. If 'file' doesn't exist, it is created.
If it does, itscontent is overwritten. - command >> file: Redirect the output of 'command' to be written to the end of 'file'. If 'file' doesn't exist,
it is created. If it does, output is written to end of the file, leaving its existing content intact.

# Processes

Under UNIX, a process encompasses all the information that the operating system must maintain to track the context
of a single execution of a single program [4]. For instance if I run 'sleep 30' 10 times via a script, which just
idles for 30 seconds and then exits, 10 times, a new process is created for each instance. This allows the operating
system to manage the execution of processes on the CPU efficiently, and it also allows various executing programs
to communicate with each other while running.

When a process is run in the foreground (e.g. sleep 30), it stops you from running any other programs until it has
finished. Background processes however, allow you to continue doing other things while the process finishes its work.
To achieve this functionality in this shell, run external commands as:

    sleep 30 &

This will run the 'sleep 30' command as before, but it will do it in the background meaning you can still enter
other commands in the meantime.

By default, child processes inherit the environment variables of the process which created it (its parent).
Child processes are instantiated with a 'parent' environment variable, which holds the value of the full path
of the shell executable which created it.

# References

[1] "About the shell in Unix" Indiana University. https://kb.iu.edu/d/agvf [accessed 24th March 2024].

[2] D. Hansen, "Chapter 8: Environment variables" Office of Research Computing, Brigham Young University.
https://rc.byu.edu/documentation/unix-tutorial/unix9.php [accessed 24th March 2024]

[3] M. A. Thomas "I/O Redirection and Pipes" University of Cincinnati.
https://homepages.uc.edu/~thomam/Intro_Unix_Text/IO_Redir_Pipes.html [accessed 24th March 2024]

[4] Silberschatz, Galvin and Gagne, "Process Management, Chapter 21: The Linux System"
Operating System Concepts with Java – 8th Edition.
https://codex.cs.yale.edu/avi/os-book/OS8/os8j/slide-dir/PDF-dir/ch21.pdf [accessed 24th March 2024]
