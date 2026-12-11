/*
 * perl16: reopening STDOUT and STDERR in the runtime build (stdredir.c).
 */

#ifndef PERL16_STDREDIR_H
#define PERL16_STDREDIR_H

int p16_stdredir(FILE *std, FILE *fp);
int p16_stdclose(FILE *std);

#endif
