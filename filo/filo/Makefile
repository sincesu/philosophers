NAME = philo
SRC =	error_handler.c \
		fork_handler.c \
		main.c \
		philo_actions.c \
		philo_handler.c \
		philo_utils.c \
		routine.c \
		thread_handler.c \
		time_handler.c 

OBJ = $(SRC:.c=.o)
CC = cc
CFLAGS = -Wall -Wextra -Werror

all: $(NAME)

$(NAME) : $(OBJ)
	$(CC) $(CFLAGS) $(OBJ) -o $(NAME)

clean:
	rm -f $(OBJ)

fclean: clean
	rm -f $(NAME)

re: fclean all

.PONY: all clean fclean re