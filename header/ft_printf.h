/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   ft_printf.h                                        :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: nguerrab <nguerrab@student.1337.ma>        +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/11/03 15:34:13 by nguerrab          #+#    #+#             */
/*   Updated: 2026/11/29 18:36:32 by nguerrab         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#ifndef FT_PRINTF_H
# define FT_PRINTF_H

# include <stdarg.h>
# include <unistd.h>

int	ft_printf(const char *s, ...);
int	ft_printf_float(float nb, int *c);
int	ft_manita(const char *str, int *c, va_list arg);
int	ft_printf_char(char s, int *c);
int	ft_printf_str(char *str, int *c);
int	ft_printf_nbr(int nb, int *c);

#endif
