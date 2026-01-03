# Variables
FILES = \
	ft_atoi.c \
	ft_bzero.c \
	ft_calloc.c \
	ft_isalnum.c \
	ft_isalpha.c \
	ft_isascii.c \
	ft_isdigit.c \
	ft_isprint.c \
	ft_itoa.c \
	ft_memchr.c \
	ft_memcmp.c \
	ft_memcpy.c \
	ft_memmove.c \
	ft_memset.c \
	ft_putchar_fd.c \
	ft_putendl_fd.c \
	ft_putnbr_fd.c \
	ft_putstr_fd.c \
	ft_split.c \
	ft_strchr.c \
	ft_strdup.c \
	ft_striteri.c \
	ft_strjoin.c \
	ft_strlcat.c \
	ft_strlcpy.c \
	ft_strlen.c \
	ft_strmapi.c \
	ft_strncmp.c \
	ft_strnstr.c \
	ft_strrchr.c \
	ft_strtrim.c \
	ft_substr.c \
	ft_tolower.c \
	ft_toupper.c

BONUS = \
	ft_lstadd_back_bonus.c \
	ft_lstadd_front_bonus.c \
	ft_lstclear_bonus.c \
	ft_lstdelone_bonus.c \
	ft_lstiter_bonus.c \
	ft_lstlast_bonus.c \
	ft_lstmap_bonus.c \
	ft_lstnew_bonus.c \
	ft_lstsize_bonus.c

HEADERS = libft.h
SRC = .
INC = .
NAME = libft.a


# Commandes
CC 				:= cc
AR 				:= ar -rcs
RL				:= ranlib

FLAGS			:= -Wall -Wextra -Werror
DEBUG_FLAGS_1 	:= $(FLAGS) -g3 -O0
DEBUG_FLAGS_2 	:= $(DEBUG_FLAGS_1) -fsanitize=address -fsanitize=undefined -fsanitize=leak
DEBUG_FLAGS_3 	:= $(DEBUG_FLAGS_2) -fno-omit-frame-pointer -fstack-protector-strong

RMOBJ = rm -f $(OBJS_FILES) $(OBJS_BONUS)
RMLIB = rm -f $(NAME)

# substituer UNIQUEMENT dans la liste FILES les noms *.c en ./srcs/*.o
OBJS_FILES = $(patsubst %.c, $(SRC)/%.o, $(FILES))
OBJS_BONUS = $(patsubst %.c, $(SRC)/%.o, $(BONUS))

# Détection de la cible "bonus"
# Si "bonus" est parmi les objectifs, ajouter les objets bonus
OBJS = $(OBJS_FILES)
ifneq (,$(filter bonus,$(MAKECMDGOALS)))
    OBJS += $(OBJS_BONUS)
endif

# Regle par défaut : compilation standard
all: $(NAME)

# Cible "bonus"
bonus: $(NAME)

# Regle principale pour créer la bibliotheque avec les fichiers standard
$(NAME): $(OBJS)
	$(AR) $(NAME) $(OBJS)
	$(RL) $(NAME)
	
# Regle statique pour ne compiler uniquement le contenu de la liste
$(OBJS): $(SRC)/%.o: $(SRC)/%.c $(INC)/$(HEADERS)
	$(CC) $(FLAGS) -I$(INC) -c $< -o $@



# Regles pour deboguer avec ASan
debug_00: fclean
	$(MAKE) -j bonus
debug_a1: fclean
	$(MAKE) FLAGS="$(DEBUG_FLAGS_1)" -j bonus
debug_a2: fclean
	$(MAKE) FLAGS="$(DEBUG_FLAGS_2)" -j bonus
debug_a3: fclean
	$(MAKE) FLAGS="$(DEBUG_FLAGS_3)" -j bonus


clean:
	$(RMOBJ)

# utilisation de $(MAKE) clean, car clean tout seul veut pas marcher
fclean: clean
	$(RMLIB)

re: fclean
	$(MAKE) all

.PHONY: clean fclean re debug