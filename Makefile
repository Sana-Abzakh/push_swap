# **************************************************************************** #
#                                                                              #
#                                                         :::      ::::::::    #
#    Makefile                                           :+:      :+:    :+:    #
#                                                     +:+ +:+         +:+      #
#    By: sabzakh <marvin@42.fr>                     +#+  +:+       +#+         #
#                                                 +#+#+#+#+#+   +#+            #
#    Created: 2026/12/02 14:19:20 by sabzakh           #+#    #+#              #
#    Updated: 2026/12/04 20:24:12 by sabzakh          ###   ########.fr        #
#                                                                              #
# **************************************************************************** #


NAME		= push_swap.a

CC			= cc
CFLAGS		= -Wall -Wextra -Werror
AR			= ar rcs
RM			= rm -f

LIBFT_DIR	= libft
LIBFT		= $(LIBFT_DIR)/libft.a

FT_PRINTF_DIR	= ft_printf
FT_PRINTF		= $(FT_PRINTF_DIR)/printf.a

SRCS		= main.c disorder.c parser.c create_stack.c parse_argv.c test.c push.c swap.c rotate.c \
				reverse_rotate.c sort_helpers.c sort_helpers2.c complex.c bench_helpers.c simple.c \
				bench.c

OBJS		= $(SRCS:.c=.o)

all: $(NAME)

$(LIBFT):
	$(MAKE) -C $(LIBFT_DIR)

$(FT_PRINTF):
	$(MAKE) -C $(FT_PRINTF_DIR)

$(NAME): $(OBJS) $(LIBFT) $(FT_PRINTF)
	cp $(LIBFT) $(NAME) 
	cp $(FT_PRINTF) $(NAME) 
	$(AR) $(NAME) $(OBJS)

%.o: %.c push_swap.h
	$(CC) $(CFLAGS) -I. -I$(LIBFT_DIR) -I$(FT_PRINTF_DIR) -c $< -o $@

clean:
	$(RM) $(OBJS)
	$(MAKE) -C $(LIBFT_DIR) clean
	$(MAKE) -C $(FT_PRINTF_DIR) clean

fclean: clean
	$(RM) $(NAME)
	$(MAKE) -C $(LIBFT_DIR) fclean
	$(MAKE) -C $(FT_PRINTF_DIR) fclean

re: fclean all

.PHONY: all clean fclean re
