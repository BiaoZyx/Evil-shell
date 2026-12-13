/* vim: set ts=8 sw=8 nu rnu sts=8 et: */
#ifndef SH_OPERATE_H
#define SH_OPERATE_H

#include "operation.h"

/* Execute one parsed command tree. Returns a shell exit status. */
int evil_operate(COMMAND_T * nullable command);

/* Parse and execute one source string in the persistent shell arena. */
int evil_shell_run_string(const char * nonnull source);

/* Set $0 and positional parameters ($1...). Pointers must outlive the shell. */
void evil_shell_set_args(const char * arg0, int argc, char * const argv[]);

/* True once an `exit` builtin has run. */
bool evil_shell_exit_requested(void);

/* Release session arena and function definitions. */
int evil_shell_shutdown(void);

/* Read a shopt option (false when unknown). */
bool evil_shopt_get(const char *name);

/* Programmable completion for a command line; returns false when no spec. */
bool evil_complete_spec(const char *line, size_t cursor,
                        bool (*emit)(const char *name, void *arg), void *arg);

/* Custom key binding set by `bind -x`; NULL when unbound. */
const char * evil_binding_lookup(int key);

/* Expand PS1/PS2 (backslash escapes and promptvars). Caller frees. */
char * evil_expand_prompt(const char * text);

/* Shell is interactive (-i, or no -c/script and stdin is a terminal). */
void evil_shell_set_interactive(bool value);
bool evil_shell_is_interactive(void);

/* Apply command-line options (-e, -u, -x, -o name, ...). */
bool evil_shell_set_option_by_flag(char flag, bool enable);
bool evil_shell_set_option_by_name(const char * name, bool enable);

/* Set up terminal job control when running interactively. */
void evil_shell_init_interactive(void);

/* Whether the interactive shell should ignore EOF (set -o ignoreeof). */
bool evil_option_ignoreeof(void);
bool evil_option_vi_mode(void);

/* Emit command-name completion candidates (builtins, functions, PATH). */
void evil_complete_command(const char * prefix,
                           bool (*emit)(const char * name, void * arg),
                           void * arg);

#endif /* SH_OPERATE_H */
