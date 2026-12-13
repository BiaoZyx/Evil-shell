/* vim: set ts=8 sw=8 nu rnu sts=8 et: */
#ifndef SH_LINEEDIT_H
#define SH_LINEEDIT_H

#include "evilgeneral.h"

/* Read one line with editing, completion, suggestions and highlighting.
   Returns a malloc'ed line without the newline, or NULL on EOF. */
char * nullable evil_readline(const char * nonnull prompt);

/* History access for the fc builtin. */
size_t evil_history_count(void);
const char * nullable evil_history_at(size_t index);
void evil_history_push(const char * nonnull line);

#endif /* SH_LINEEDIT_H */
