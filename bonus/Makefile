# **************************************************************************** #
#                                                                              #
#                                                         :::      ::::::::    #
#    Makefile                                           :+:      :+:    :+:    #
#                                                     +:+ +:+         +:+      #
#    By: nguerrab <nguerrab@student.1337.ma>        +#+  +:+       +#+         #
#                                                 +#+#+#+#+#+   +#+            #
#    Created: 2026/10/23 14:00:29 by nguerrab          #+#    #+#              #
#    Updated: 2026/12/03 14:47:54 by nguerrab         ###   ########.fr        #
#                                                                              #
# **************************************************************************** #

NAME = checker
CC = cc
FLAGS = -Wall -Wextra -Werror

SRC = checker.c cr_main.c cr_main_U3.c cr_main_U.c cr_op_stack.c cr_op_stack_r.c cr_stack_U2.c cr_stack_U.c get_next_line.c get_next_line_utils.c
OBJC = $(SRC:%.c=%.o)

.PHONY: clean
all: $(NAME)

clean:
	rm -f $(OBJC)

fclean:	clean
	rm -rf push_swap

re: fclean all

$(NAME): $(OBJC)
	$(CC) $(FLAGS) $(OBJC) -o $(NAME)
 
%.o: %.c push_swap.h
	$(CC) $(FLAGS) -c $< -o $@

