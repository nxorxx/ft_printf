/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   ft_printf.c                                        :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: dchernyk <dchernyk@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/05/03 20:49:21 by dchernyk          #+#    #+#             */
/*   Updated: 2026/05/03 21:58:09 by dchernyk         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "ft_printf.h"

static int	ft_putchar(char c)
{
	write(1, &c, 1);
	return (1);
}

static int	ft_putstr(char *str)
{
	int	i;

	i = 0;
	while (str[i])
	{
		ft_putchar(str[i]);
		i++;
	}
	return (i);
}

static	int	put_base(unsigned int n, unsigned int base, int hexcase)
{
	int	bytes_counter;

	bytes_counter = 0;
	if (n > base)
	{
		bytes_counter += put_base((n / base), base, hexcase);
		bytes_counter += put_base((n % base), base, hexcase);
		return(bytes_counter);
	}
	else
	{
		if (n < base)
			bytes_counter += ft_putchar(n + '0');
		else if (n <= base && hexcase == 1)
			bytes_counter += ft_putchar((n - 10) + 'a');
		else if (n <= base && hexcase == 2)
			bytes_counter += ft_putchar((n - 10) + 'A');
		
	}
	return(bytes_counter);
}

static int	switch_type(char c, va_list *args)
{
	if (c == 'c')
		return (ft_putchar(va_arg(*args, int)));
	else if (c == 's')
		return (ft_putstr(va_arg(*args, char *)));
	else if (c == 'p')
		return (put_base(va_arg(*args, unsigned int), 16, 1));
	else if (c == 'd')
		return (put_base(va_arg(*args, int), 10, 0));
	else if (c == 'i')
		return (put_base(va_arg(*args, int), 10, 0));
	else if (c == 'u')
		return (put_base(va_arg(*args, unsigned int), 10, 0));
	else if (c == 'x')
		return (put_base(va_arg(*args, unsigned int), 16, 1));
	else if (c == 'X')
		return (put_base(va_arg(*args, unsigned int), 16, 2));
	else if (c == '%')
		return (ft_putchar('%'));
	return (0);
}

int	ft_printf(const char *format, ...)
{
	va_list	args;
	int	bytes_counter;

	bytes_counter = 0;
	va_start(args, format);
	while (*format)
	{
		if (*format == '%' && *(format + 1) != '\0')
		{
			format++;
			bytes_counter += switch_type(*format, &args);
		}
		else
			bytes_counter += ft_putchar(*format);
		format++;
	}
	va_end(args);
	return (bytes_counter);
}

/*int main(void)
{
	
	ft_printf("Hello %s, number %d", "World", 43443433);
	return (0);
}*/