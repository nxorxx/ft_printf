#include <stdio.h>
#include <stdarg.h>
#include <stdlib.h>
#include <unistd.h>

static void ft_putchar(char c)
{
	write(1, &c, 1);
}

static void ft_putstr(char *str)
{
	int	i;

	i  = 0;
	while (str[i])
	{
		ft_putchar(str[i]);
		i++;
	}
}
static void	put_num(unsigned int n)
{
	if (n > 10)
	{
		put_num(n / 10);
		put_num(n % 10);
	}
	else if (n <= 10)
			ft_putchar(n + '0');
}

static void	put_hexl(unsigned int n)
{
	if (n > 16)
	{
		put_hexl(n / 16);
		put_hexl(n % 16);
	}
	else
	{
		if (n <= 10)
			ft_putchar(n + '0');
		else if (n <= 16)
			ft_putchar((n - 10) + 'a');	
	}
}

static void	put_hexu(unsigned int n)
{
	if (n > 16)
	{
		put_hexu(n / 16);
		put_hexu(n % 16);
	}
	else
	{
		if (n <= 10)
			ft_putchar(n + '0');
		else if (n <= 16)
			ft_putchar((n - 10) + 'A');	
	}
}

static void switch_type(char c, va_list *args)
{
		if (c == 'c')
			return (ft_putchar(va_arg(*args, int)));
		else if (c == 's')
			return (ft_putstr(va_arg(*args, char *)));
		else if (c == 'p')
			return (put_hexl(va_arg(*args, unsigned int)));
		else if (c == 'd')
			return (put_num(va_arg(*args, int)));
		else if (c == 'i')
			return (put_num(va_arg(*args, int)));
		else if (c == 'u')
			return (put_num(va_arg(*args, unsigned int)));
		else if (c == 'x')
			return (put_hexl(va_arg(*args, unsigned int)));
		else if (c == 'X')
			return (put_hexu(va_arg(*args, unsigned int)));
		else if (c == '%')
			return (ft_putchar('%'));
}

void ft_printf(const char *format, ...)
{
	va_list args;

	va_start(args, format);
	while (*format)
	{
		if (*format == '%' && *(format + 1) != '\0')
		{
			format++;
			switch_type(*format, &args);
		}
		else
			ft_putchar(*format);
		format++;
	}
	va_end(args);
}

/*int main(void)
{
	
	ft_printf("Hello %s, number %d", "World", 43443433);
	return (0);
}*/