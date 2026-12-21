#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <sys/types.h>
#include <sys/wait.h>
#include <unistd.h>

extern char **environ;

/**
 * join_path - Builds a command path from a directory and command
 * @directory: Directory from PATH
 * @directory_length: Length of the directory name
 * @command: Command name
 *
 * Return: Allocated command path, or NULL on failure
 */
static char *join_path(const char *directory, size_t directory_length,
		const char *command)
{
	size_t command_length = strlen(command);
	char *path;

	path = malloc(directory_length + command_length + 2);
	if (path == NULL)
		return (NULL);
	if (directory_length == 0)
	{
		path[0] = '.';
		path[1] = '/';
		strcpy(path + 2, command);
	}
	else
	{
		memcpy(path, directory, directory_length);
		path[directory_length] = '/';
		strcpy(path + directory_length + 1, command);
	}
	return (path);
}

/**
 * find_command - Finds an executable command in PATH
 * @command: Command name to find
 *
 * Return: Allocated executable path, or NULL if not found
 */
static char *find_command(const char *command)
{
	const char *path_value = NULL, *entry, *separator;
	char **environment;
	char *candidate;
	size_t directory_length;

	if (strchr(command, '/') != NULL)
	{
		if (access(command, X_OK) != 0)
			return (NULL);
		candidate = malloc(strlen(command) + 1);
		if (candidate != NULL)
			strcpy(candidate, command);
		return (candidate);
	}
	for (environment = environ; *environment != NULL; environment++)
	{
		if (strncmp(*environment, "PATH=", 5) == 0)
		{
			path_value = *environment + 5;
			break;
		}
	}
	if (path_value == NULL)
		return (NULL);
	entry = path_value;
	while (1)
	{
		separator = strchr(entry, ':');
		directory_length = separator ? (size_t)(separator - entry) :
			strlen(entry);
		candidate = join_path(entry, directory_length, command);
		if (candidate == NULL)
			return (NULL);
		if (access(candidate, X_OK) == 0)
			return (candidate);
		free(candidate);
		if (separator == NULL)
			break;
		entry = separator + 1;
	}
	return (NULL);
}

/**
 * parse_line - Splits a command line into arguments
 * @line: Command line to split
 *
 * Return: NULL-terminated argument array, or NULL on allocation failure
 */
static char **parse_line(char *line)
{
	char *token;
	char **arguments, **expanded;
	size_t count = 0, capacity = 8, index;

	arguments = malloc(capacity * sizeof(*arguments));
	if (arguments == NULL)
		return (NULL);
	token = strtok(line, " 	");
	while (token != NULL)
	{
		if (count + 1 >= capacity)
		{
			capacity *= 2;
			expanded = malloc(capacity * sizeof(*arguments));
			if (expanded == NULL)
			{
				free(arguments);
				return (NULL);
			}
			for (index = 0; index < count; index++)
				expanded[index] = arguments[index];
			free(arguments);
			arguments = expanded;
		}
		arguments[count++] = token;
		token = strtok(NULL, " 	");
	}
	arguments[count] = NULL;
	return (arguments);
}

/**
 * execute_command - Runs a command with its arguments
 * @arguments: NULL-terminated command and arguments
 * @program_name: Shell name used in error messages
 * @line_number: Current input line number
 *
 * Return: Command exit status
 */
static int execute_command(char **arguments, const char *program_name,
		unsigned int line_number)
{
	char *command_path;
	pid_t child;
	int status;
	char newline = 10;

	command_path = find_command(arguments[0]);
	if (command_path == NULL)
	{
		fprintf(stderr, "%s: %u: %s: not found", program_name,
			line_number, arguments[0]);
		write(STDERR_FILENO, &newline, 1);
		return (127);
	}
	child = fork();
	if (child == -1)
	{
		perror(program_name);
		free(command_path);
		return (1);
	}
	if (child == 0)
	{
		execve(command_path, arguments, environ);
		fprintf(stderr, "%s: %u: %s: not found", program_name,
			line_number, arguments[0]);
		write(STDERR_FILENO, &newline, 1);
		free(command_path);
		_exit(127);
	}
	free(command_path);
	if (waitpid(child, &status, 0) == -1)
	{
		perror(program_name);
		return (1);
	}
	if (WIFEXITED(status))
		return (WEXITSTATUS(status));
	if (WIFSIGNALED(status))
		return (128 + WTERMSIG(status));
	return (1);
}

/**
 * main - Runs a simple shell
 * @argc: Number of command-line arguments
 * @argv: Command-line argument vector
 *
 * Return: Last command status
 */
int main(int argc, char **argv)
{
	char *line = NULL;
	char **arguments;
	size_t capacity = 0;
	ssize_t length;
	unsigned int line_number = 0;
	int interactive, last_status = 0;

	if (argc < 1 || argv == NULL || argv[0] == NULL)
		return (1);
	interactive = isatty(STDIN_FILENO);
	while (1)
	{
		if (interactive)
		{
			printf("($) ");
			fflush(stdout);
		}
		length = getline(&line, &capacity, stdin);
		if (length == -1)
			break;
		line_number++;
		if (length > 0 && line[length - 1] == 10)
			line[length - 1] = 0;
		if (length > 1 && line[length - 2] == 13)
			line[length - 2] = 0;
		arguments = parse_line(line);
		if (arguments == NULL || arguments[0] == NULL)
		{
			free(arguments);
			continue;
		}
		if (strcmp(arguments[0], "exit") == 0)
		{
			free(arguments);
			break;
		}
		last_status = execute_command(arguments, argv[0], line_number);
		free(arguments);
	}
	free(line);
	return (last_status);
}
