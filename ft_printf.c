
#include "ft_printf.h"
#include "libft.h"

void	ft_putnbr_base(long int n, char *cad)
{
	int		i;
	int		num;

	i = 0;
	num = 0;
	while (cad[i])
		i++;
	if (n < 0)
	{
		write(1, "-", 1);
		ft_putnbr_base(-n, cad);
	}
	else
	{
		if (n < i)
			write(1, &cad[n], 1);
		else
		{
			num = n % i;
			ft_putnbr_base(num / i, cad);
			write(1, &cad[num], 1);
		}
	}
	return ;
}

void	ft_check2(va_list args, char const *s, int i)
{
	int		d;

	if (s[i + 1] == 'd' || s[i + 1] == 'i')
	{
		d = va_arg(args, int);
		ft_putnbr_fd(d, 1);
	}
	else if (s[i + 1] == 'x')
	{
		d = va_arg(args, int);
		ft_putnbr_base(d, "0123456789abcdef");
	}
	else if (s[i + 1] == 'X')
	{
		d = va_arg(args, int);
		ft_putnbr_base(d, "0123456789ABCDEF");
	}
	else if (s[i + 1] == 'u')
	{
		d = va_arg(args, int);
		d = (unsigned int)d;
		ft_putnbr_fd(d, 1);
	}
	else if (s[i + 1] == '%')
		write(1, "%", 1);
}

void	ft_check(va_list args, char const *s, int i)
{
	char	c;
	char	*p;
	//void	*ptr;

	if (s[i + 1]  == 'c')
	{
		c = va_arg(args, int);
		write(1, &c, 1);
	}
	else if (s[i + 1]  == 's')
	{
		p = va_arg(args, char *);
		ft_putstr_fd(p, 1);
	}
/*	else if (s[i + 1] == 'p')
	{
		ptr = va_arg(args, void *);
		ft_putnbr_base(ptr, "0123456789abcdef");
	}*/
	
	else
		ft_check2(args, s, i);
	return ;
}

int		ft_printf(char const *s, ...)
{
	va_list		args;
	int			i;

	i = 0;
	va_start(args, s);
	while (s[i])
	{
		if (s[i] == '%')
		{
			ft_check(args, s, i);
			i++;
		}
		else
			write(1, &s[i], 1);
		i++;
	}
	va_end(args);
	return (0);
}

int	main(void)
{
	ft_printf("Esto funciona?");
	return (0);
}

