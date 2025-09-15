NAME = pipex

SOURCES = main.c \
			./srcs/command_handling.c \
			./srcs/exit_handling.c \
			./srcs/execution_handling.c \
			./srcs/allocation_handling.c \
			./srcs/here_doc_initialisation.c \
			./srcs/here_doc_allocation.c \

OBJECTS = $(SOURCES:%.c=%.o)

LIBFT = ./libft/libft.a

CFLAGS += -Wall -Wextra -Werror -g3 -Isrcs -Ilibft
CC = cc

%.o :	%.c
	$(CC) $(CFLAGS) -c $< -o $@

all: $(NAME)

$(NAME) : $(OBJECTS) $(LIBFT)
	$(CC) $(CFLAGS) $(OBJECTS) -L ./libft/ -lft -o $(NAME)

$(LIBFT) :
	$(MAKE) -C libft

clean :
	rm -f $(OBJECTS)
	cd ./libft/ && make clean

fclean: clean
	rm -f $(NAME)
	cd ./libft/ && make fclean

re: fclean all

.PHONY: all clean fclean re
