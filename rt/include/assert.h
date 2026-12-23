#ifndef SIM_ASSERT_H
#define SIM_ASSERT_H
#ifdef NDEBUG
#define assert(x) ((void)0)
#else
void __sim_assert_fail(const char *expr, const char *file, int line);
#define assert(x) ((x) ? (void)0 : __sim_assert_fail(#x, __FILE__, __LINE__))
#endif
#endif
