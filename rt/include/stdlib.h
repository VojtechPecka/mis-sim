#ifndef SIM_STDLIB_H
#define SIM_STDLIB_H
#include <stddef.h>
#define RAND_MAX 2147483647
#define EXIT_SUCCESS 0
#define EXIT_FAILURE 1
typedef struct { int quot, rem; } div_t;
typedef struct { long quot, rem; } ldiv_t;
int abs(int); long labs(long); long long llabs(long long);
div_t div(int,int); ldiv_t ldiv(long,long);
int atoi(const char*); long atol(const char*); long long atoll(const char*); double atof(const char*);
long strtol(const char*,char**,int); unsigned long strtoul(const char*,char**,int);
long long strtoll(const char*,char**,int); unsigned long long strtoull(const char*,char**,int);
double strtod(const char*,char**); float strtof(const char*,char**);
int rand(void); void srand(unsigned);
void *malloc(size_t); void *calloc(size_t,size_t); void *realloc(void*,size_t); void free(void*);
void qsort(void*,size_t,size_t,int(*)(const void*,const void*));
void *bsearch(const void*,const void*,size_t,size_t,int(*)(const void*,const void*));
char *itoa(int,char*,int); char *ltoa(long,char*,int); char *utoa(unsigned,char*,int); char *ultoa(unsigned long,char*,int);
void exit(int) __attribute__((noreturn)); void abort(void) __attribute__((noreturn));
#endif
