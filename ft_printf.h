
#ifndef FT_PRINTF_H
#define FT_PRINTF_H

#include <unistd.h>
#include <stdarg.h>


int		ft_printf(char const *, ...);
void	ft_check(va_list *args, char c, int *count);
void	ft_putnbr_hex(unsigned long n, char *cad, int *count);
void	ft_putnbr(long int n, int *count);
void	ft_putchar(char c, int *count);
void	ft_putstr(char *str, int *count);
void	ft_putptr(void *ptr, int *count);

#endif
