/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   ft_printf.h                                        :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: aisfi <marvin@42.fr>                       +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/11/12 10:15:44 by aisfi             #+#    #+#             */
/*   Updated: 2026/11/30 11:33:13 by aisfi            ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#ifndef FT_PRINTF_H
# define FT_PRINTF_H

# include <stdarg.h>
# include <unistd.h>

int	ft_printf(int fd, const char *fmt, ...);
int	ft_puthex_lower(int fd, unsigned int n);
int	ft_puthex_upper(int fd, unsigned int n);
int	ft_putchar(int fd, int c);
int	ft_putstr(int fd, char *s);
int	ft_putaddr(int fd, void *p);
int	ft_putnbr(int fd, int n);
int	ft_putun_nbr(int fd, unsigned int n);
int	ft_putaddr_helper(int fd, unsigned long d);
int	ft_putfloat(int fd, double d);

#endif
