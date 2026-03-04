
#include "ft_printf.h"

void	ft_putchar(char c, int *count)
{
	*count += write(1, &c, 1);
	return ;
}

void	ft_putstr(char *str, int *count)
{
	int		i;

	i = 0;
	if (str == NULL)
	{	
		*count += write(1, "(null)", 6);
		return ;
	}
	while(str[i])
	{
		*count += write(1, &str[i], 1);
		i++;
	}
	return ;
}

void	ft_putnbr(long int n, int *count)
{
	char	c;

	if (n < 0)
	{
		*count += write(1, "-", 1);
		ft_putnbr(-n, count);	
	} 
	else
	{
		if (n <= 9)
		{
			c = n + '0';
			*count += write(1, &c, 1);
		}
		else 
		{
			c = n % 10 + '0';
			ft_putnbr(n / 10, count);
			*count += write(1, &c, 1);
		}
	}
	return ;
}
