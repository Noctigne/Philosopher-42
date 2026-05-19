include animation/assets.mk
include animation/dragon.mk
include animation/loading.mk
include animation/rocket.mk
include animation/train.mk

CC= cc

CFLAGS= -Wall -Werror -Wextra -g

NAME= philo
BONUS_NAME= philo_bonus

OBJ_DIR= objs
OBJ_DIR_BONUS= objs/philo_bonus

SRCS_DIR= srcs
BONUS_DIR= srcs/philo_bonus

SRC_FILES= philosopher.c philo_clean.c philo_utils.c philo_init.c philo_routine.c philo_death.c philo_yumyum.c philo_parsing.c
SRC_FILES_BONUS= bonus_philosopher.c bonus_philo_clean.c bonus_philo_utils.c bonus_philo_init.c bonus_philo_routine.c bonus_philo_death.c bonus_philo_yumyum.c bonus_philo_parsing.c

SOURCES= $(addprefix $(SRCS_DIR)/, $(SRC_FILES))
SOURCES_BONUS= $(addprefix $(BONUS_DIR)/, $(SRC_FILES_BONUS))

OBJECTS= $(SOURCES:$(SRCS_DIR)/%.c=$(OBJ_DIR)/%.o)
OBJECTS_BONUS= $(SOURCES_BONUS:$(BONUS_DIR)/%.c=$(OBJ_DIR_BONUS)/%.o)

all:
	@$(MAKE) --no-print-directory $(NAME)

$(OBJ_DIR)/%.o: $(SRCS_DIR)/%.c
	@mkdir -p $(dir $@)
	@$(CC) $(CFLAGS) -I includes -c $< -o $@
	$(call progress_bar)

$(NAME): $(OBJECTS)
	@printf "\n"
	@$(CC) $(CFLAGS) $(OBJECTS) -o $(NAME)

bonus: $(OBJECTS_BONUS)
	@printf "\n"
	@$(CC) $(CFLAGS) $(OBJECTS_BONUS) -o $(BONUS_NAME)

dragon:
	$(call dragon)
	$(call dragon_fire)

rocket:
	$(call rocket)
	$(call launch_rocket)

train:
	$(call train)
	@bash animation/script_train.sh

clean:
	@$(eval CURRENT_FILE=0)
	@echo "$(RED)$(TRASH)  Removing objects ($(NAME))$(RESET)"
	@rm -rf $(OBJECTS)

fclean:
	@echo "$(RED)$(TRASH)  Removing objects ($(NAME))$(RESET)"
	@rm -rf $(OBJECTS)
	@echo "$(RED)$(TRASH)  Removing binary  ($(NAME))$(RESET)"
	@rm -rf $(NAME) $(OBJ_DIR) $(BONUS_NAME)

re: fclean all

.PHONY : all clean fclean re dragon rocket train bonus
.ONESHELL: