# enseaSH_Guedouar_Nori
(Rania Guedouar and Widad Nori)


Q1 : The program displays a welcome message and the prompt "enseash % ". We use write with STDOUT_FILENO instead of printf, because printf uses a buffer and does not work well with read and write. We made a function print_message to display messages, so we don't repeat the write each time. If write returns -1, the program stops with EXIT_FAILURE.

<img width="1241" height="203" alt="image" src="https://github.com/user-attachments/assets/52884228-03e8-4041-a2fd-8b0c793ca7c1" />


Q2 : The shell now runs in a loop : it shows the prompt, reads the command, executes it and shows the prompt again. To read the command we use read on STDIN_FILENO. read does not add the '\0' at the end of the string so we add it ourselves. We also replace the '\n' (Enter key) by '\0', otherwise execlp looks for "date\n" and doesn't find it. We read MAX_INPUT_SIZE - 1 bytes to keep space for the '\0'. 
To execute the command we use fork : the child does execlp to become the command, and the parent waits for it with wait. We need fork because exec replaces the process, so without it the shell would disappear after the first command. If execlp fails (unknown command), the child prints the error with perror and does exit, otherwise the child would continue in the loop and we would have 2 shells. 
Difficulty : at first date didn't work because of the '\n' at the end of the input.

<img width="1176" height="181" alt="image" src="https://github.com/user-attachments/assets/a1ee5147-1b32-4375-983f-3f9e11163996" />


Q3 : The shell stops when the user types exit or presses ctrl+d, and displays "Bye bye...". We compare the input with "exit" using strncmp (we can't use == on strings because it compares the addresses). We compare strlen("exit") + 1 characters to also check the '\0', so "exitt" doesn't quit the shell. exit is not a real program (execlp didn't find it in Q2), so the shell handles it itself without fork. For ctrl+d, read returns 0. We print a '\n' before "Bye bye..." because the user didn't press Enter.

<img width="1176" height="181" alt="image" src="https://github.com/user-attachments/assets/65d1ba92-a193-4541-bb77-8b8ed02bedc7" />


Q4 : The prompt shows the exit code or the signal of the previous command : enseash [exit:0] % or enseash [sign:9] %.
run_command now returns the status filled by wait. We decode it with the macros seen in TDm1 : WIFEXITED and WEXITSTATUS if the command ended normally, WIFSIGNALED and WTERMSIG if it was killed by a signal (slide 48/138 in class course).
We build the prompt with snprintf (it only writes in an array, it doesn't display anything) and then display it with write.
Before the first command there is no status, so we display the simple prompt (variable command_executed).
Tests :
- date gives [exit:0]
- toto (unknown command) gives [exit:1], because the child does exit(EXIT_FAILURE) when execlp fails
- cat waits for the keyboard, we killed it from another terminal with pkill -9 cat, it gives [sign:9]
We used cat and not sleep 100 because our shell does not handle arguments yet (Q6).

<img width="947" height="279" alt="image" src="https://github.com/user-attachments/assets/4f92c152-4994-460c-88a0-ad4dc3a454c7" />


Q5 : 
(still in progress)
We want to show the execution time in the prompt, like enseash [exit:0|10ms] %.

 (we can take the time with clock_gettime just before and just after the command (around fork and wait), and compute the difference)
But, : we are not quite sure yet which clock to use (CLOCK_REALTIME or CLOCK_MONOTONIC) -> CLOCK_MONOTONIC

(First idea of code : )
```
struct timespec start, end;
clock_gettime(CLOCK_MONOTONIC, &start);
status = run_command(input);
clock_gettime(CLOCK_MONOTONIC, &end);
duration =

```

<img width="975" height="402" alt="image" src="https://github.com/user-attachments/assets/c52c03ba-608f-48ed-b563-e6df93010ba3" />


and then :


<img width="931" height="296" alt="image" src="https://github.com/user-attachments/assets/4e43bca4-2dfa-4a58-91c1-e73dd00adf89" />

------------------------------------------------------------------------------------------------------------------------------------------------------------------------
We also downloaded fortune at the end : 
<img width="974" height="114" alt="image" src="https://github.com/user-attachments/assets/1c08c84a-5eeb-4c14-83b6-83d0dccf4088" />
<img width="936" height="50" alt="image" src="https://github.com/user-attachments/assets/2fa26a4d-9c0d-4b92-ac9a-0df8a96790e2" />
