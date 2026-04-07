# **************************************************************************** #
#                                                                              #
#                                                         :::      ::::::::    #
#    Makefile                                           :+:      :+:    :+:    #
#                                                     +:+ +:+         +:+      #
#    By: parenas- <parenas-@student.42malaga.com    +#+  +:+       +#+         #
#                                                 +#+#+#+#+#+   +#+            #
#    Created: 2026/03/18 16:31:18 by parenas-          #+#    #+#              #
#    Updated: 2026/04/07 11:28:41 by parenas-         ###   ########.fr        #
#                                                                              #
# **************************************************************************** #

NAME		=	push_swap

CC			=	cc
CFLAGS		=	-Wall -Wextra -Werror
CPPFLAGS	=	-I include/

SRC_DIR		=	src/
OBJ_DIR		=	obj/

SRCS		=	$(SRC_DIR)push_swap_main.c \
				$(SRC_DIR)push_swap_utils1.c \
				$(SRC_DIR)push_swap_utils2.c \
				$(SRC_DIR)push_swap_list_utils1.c \
				$(SRC_DIR)push_swap_list_utils2.c \
				$(SRC_DIR)parse_input.c \
				$(SRC_DIR)ft_split.c \
				$(SRC_DIR)sort_types.c \
				$(SRC_DIR)sort_operations.c \
				$(SRC_DIR)radix_sort.c \
				$(SRC_DIR)normalize.c

OBJS		=	$(SRCS:$(SRC_DIR)%.c=$(OBJ_DIR)%.o)
DEPS		=	include/*.h

all: $(NAME)

$(NAME): $(OBJS)
	$(CC) $(CFLAGS) $(OBJS) -o $(NAME)

$(OBJ_DIR):
	mkdir -p $(OBJ_DIR)

$(OBJ_DIR)%.o: $(SRC_DIR)%.c $(DEPS) | $(OBJ_DIR)
	$(CC) $(CFLAGS) $(CPPFLAGS) -c $< -o $@

clean:
	rm -rf $(OBJ_DIR)

fclean: clean
	rm -f $(NAME)

re: fclean all

# ================= TESTING =================

tx: $(NAME)
	ARG=$$(seq -99999 99999 | shuf -n $(NUM) | xargs); \
	./push_swap $$ARG

t100: $(NAME)
	ARG=$$(seq -99999 99999 | shuf -n 100 | xargs); \
	./push_swap $$ARG

t500: $(NAME)
	ARG=$$(seq -99999 99999 | shuf -n 500 | xargs); \
	./push_swap $$ARG

txn: $(NAME)
	@ARG="$(ARGSTR)"; \
	echo "Usando ARG: '$$ARG'"; \
	valgrind --leak-check=full --show-leak-kinds=all --track-origins=yes ./push_swap $$ARG 2> vg.log | ./checker_linux $$ARG; \
	valgrind --leak-check=full --show-leak-kinds=all --track-origins=yes ./push_swap $$ARG 2>> vg.log | wc -l; \
	grep -A20 "HEAP SUMMARY" vg.log

cx: $(NAME)
	ARG=$$(seq -99999 99999 | shuf -n $(NUM) | xargs); \
	./push_swap $$ARG | ./checker_linux $$ARG; \
	./push_swap $$ARG | wc -l

c100: $(NAME)
	ARG=$$(seq -99999 99999 | shuf -n 100 | xargs); \
	./push_swap $$ARG | ./checker_linux $$ARG; \
	./push_swap $$ARG | wc -l

c500: $(NAME)
	ARG=$$(seq -99999 99999 | shuf -n 500 | xargs); \
	./push_swap $$ARG | ./checker_linux $$ARG; \
	./push_swap $$ARG | wc -l

vx: $(NAME)
	ARG=$$(seq -99999 99999 | shuf -n $(NUM) | xargs); \
	valgrind --leak-check=full --show-leak-kinds=all --track-origins=yes ./push_swap $$ARG 2> vg.log | ./checker_linux $$ARG; \
	valgrind --leak-check=full --show-leak-kinds=all --track-origins=yes ./push_swap $$ARG 2>> vg.log | wc -l; \
	grep -A20 "HEAP SUMMARY" vg.log

v100: $(NAME)
	ARG=$$(seq -99999 99999 | shuf -n 100 | xargs); \
	valgrind --leak-check=full --show-leak-kinds=all --track-origins=yes ./push_swap $$ARG 2> vg.log | ./checker_linux $$ARG; \
	valgrind --leak-check=full --show-leak-kinds=all --track-origins=yes ./push_swap $$ARG 2>> vg.log | wc -l; \
	grep -A20 "HEAP SUMMARY" vg.log

v500: $(NAME)
	ARG=$$(seq -99999 99999 | shuf -n 500 | xargs); \
	valgrind --leak-check=full --show-leak-kinds=all --track-origins=yes ./push_swap $$ARG 2> vg.log | ./checker_linux $$ARG; \
	valgrind --leak-check=full --show-leak-kinds=all --track-origins=yes ./push_swap $$ARG 2>> vg.log | wc -l; \
	grep -A20 "HEAP SUMMARY" vg.log

vletters: $(NAME)
	valgrind --leak-check=full --show-leak-kinds=all --track-origins=yes \
	./$(NAME) 42 abc 7 hello 3

vspaces: $(NAME)
	valgrind --leak-check=full --show-leak-kinds=all --track-origins=yes \
	./$(NAME) "   "

vnmixed: $(NAME)
	valgrind --leak-check=full --show-leak-kinds=all --track-origins=yes \
	./$(NAME) 1 22 3 "4 551 6 51 81996 26587 173" 67

.PHONY: all clean fclean re tx txn t100 t500 cx c100 c500 vx v100 v500 vletters vspaces vnmixed