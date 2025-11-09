/// wanted to do a shell because i saw it on codecrafters

/*
Example usage:
ls - l -> lists files in directory (only visible files)
ls -a -> lists all files including hidden ones (files starting with '.')
pwd -> prints the current working directory
dir -> runs the Windows 'dir' command via CreateProcess
cd <directory> -> changes the current working directory to <directory>
exit -> exits the shell

-----
The shell shows a prompt (myshell>) and waits for you to type a command.

Input is read, cleaned of the newline, and split into the command and its arguments.

Built-in commands like exit, cd, pwd, and ls are handled directly by the shell.

Other commands are run as external programs using Windows’ CreateProcess().
*/

#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <windows.h>
#include <direct.h>

#define MAX_INPUT 256
#define MAX_ARGS 20

void print_pwd()
{
    char cwd[MAX_INPUT];
    if (_getcwd(cwd, sizeof(cwd)) != NULL)
    {
        printf("%s\n", cwd);
    }
    else
    {
        perror("pwd");
    }
}

void list_dir(int show_hidden)
{
    WIN32_FIND_DATA findFileData;
    HANDLE hFind;

    char search_path[MAX_INPUT];
    snprintf(search_path, MAX_INPUT, "*");

    hFind = FindFirstFile(search_path, &findFileData);
    if (hFind == INVALID_HANDLE_VALUE)
    {
        printf("ls: no files found\n");
        return;
    }

    do
    {
        char *name = findFileData.cFileName;
        if (!show_hidden && name[0] == '.')
            continue;
        printf("%s  ", name);
    } while (FindNextFile(hFind, &findFileData) != 0);

    printf("\n");
    FindClose(hFind);
}

int main()
{
    char input[MAX_INPUT];

    while (1)
    {
        printf("myshell> ");
        fflush(stdout); // for the prompt to be printed immediately

        if (!fgets(input, sizeof(input), stdin))
        {
            break;
        }
        // this removes the newline from the str
        input[strcspn(input, "\n")] = 0;

        if (strlen(input) == 0)
            continue;

        // tokenize input
        char *args[MAX_ARGS];
        int argc = 0;
        char *token = strtok(input, " ");
        while (token != NULL && argc < MAX_ARGS - 1)
        {
            args[argc++] = token;
            token = strtok(NULL, " ");
        }
        args[argc] = NULL; // terminate for create process

        // handle built-in commands
        if (strcmp(args[0], "exit") == 0)
        {
            break;
        }
        if (strcmp(args[0], "cd") == 0)
        {
            if (argc < 2)
            {
                printf("cd: missing argument\n");
            }
            else if (!SetCurrentDirectory(args[1]))
            {
                printf("cd: directory not found: %s\n", args[1]);
            }
            continue; // create process
        }
        if (strcmp(args[0], "pwd") == 0)
        {
            print_pwd();
            continue;
        }
        if (strcmp(args[0], "ls") == 0)
        {
            int show_hidden = 0;
            if (argc > 1 && strcmp(args[1], "-a") == 0)
                show_hidden = 1;
            list_dir(show_hidden);
            continue;
        }

        // construct command line
        char cmdline[MAX_INPUT] = "";
        for (int i = 0; i < argc; i++)
        {
            strcat(cmdline, args[i]);
            if (i < argc - 1)
                strcat(cmdline, " ");
        }

        // setup process info for MSYS2 to recognize commands
        STARTUPINFO si = {sizeof(si)};
        PROCESS_INFORMATION pi;

        if (!CreateProcess(
                NULL,
                cmdline, // command line
                NULL,
                NULL,
                0,
                0,
                NULL,
                NULL,
                &si,
                &pi))
        {
            printf("Failed to run command: %s\n", cmdline);
            continue;
        }

        WaitForSingleObject(pi.hProcess, INFINITE);
        CloseHandle(pi.hProcess);
        CloseHandle(pi.hThread);
    }

    printf("Goodbye!\n");
    return 0;
}