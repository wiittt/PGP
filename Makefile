##
## EPITECH PROJECT, 2026
## G-CNA-500-PAR-5-1-mypgp-14
## File description:
## Makefile
##

NAME	=	my_pgp

SRC	=	src/main.cpp							\
		src/Utils/utils.cpp						\
		src/Utils/parsing.cpp					\
		src/Algorithm/XOR/xor.cpp				\
		src/Algorithm/AES/addKeyRound.cpp		\
		src/Algorithm/AES/Aes.cpp				\
		src/Algorithm/AES/AesCypher.cpp			\
		src/Algorithm/AES/AesDecypher.cpp		\

CXX	=	clang++

OBJ	=	$(SRC:.cpp=.o)

CXXFLAGS	=	-std=c++20 -Wall -Wextra -Werror -iquote include/ -I./include

all: $(NAME)

$(NAME): $(OBJ)
	$(CXX) -o $(NAME) $(OBJ) $(CXXFLAGS)

clean:
	$(RM) $(OBJ)

fclean: clean
	$(RM) $(NAME)

re: fclean all

.PHONY: all clean fclean re