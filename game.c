#include <stdio.h>
#include <stdlib.h>
#include <time.h>

void ShowWelcome() {
    printf("\n");
    printf("          Welcome to the game          \n");
    printf("            Guess the number          \n");
    printf("Игра угадай число - Загрузка проекта GitHub\n");
    printf("Try to guess it!\n");
}

void giveHint(int guess, int secret, int attempts)
{
    int diff = guess - secret;
    if(diff < 0) diff = -diff;

    printf("Attempt #%d: ", attempts);

    if (diff == 0)
    {
        printf("VICTORY!\n");
    }
    else if (diff <= 5)
    {
        printf("ГОРЯЧО! ОСТАЛОСЬ %d\n", diff);
    }
    else if (diff <= 15)
    {
        printf("Тепло... НЕ ХВАТАЕТ %d\n", diff);
    }
    else
    {
        printf("ХОЛОДНО. Разница %d\n", diff);
    }
}

int playGame(int maxNumber)
{
    int secret = rand() % maxNumber + 1;
    int guess;
    int attempts = 0;

    printf("Я загадал число от 1 до %d\n\n", maxNumber);

    do
    {
        printf("Введи число: ");
        scanf("%d", &guess);
        attempts++;

        giveHint(guess, secret, attempts);  // ← исправлено имя
        
        if (guess < secret)
        {
            printf("Загаданное число больше\n\n");
        }
        else if (guess != secret)
        {
            printf("Загаданное число меньше\n\n");
        }
    } while (guess != secret);

    return attempts;
}  // ← добавлена закрывающая скобка

void showHighScores(int scores[], int count)
{
    printf("\n    Records    \n");
    for (int i = 0; i < count; i++)
    {
        printf("Game %d: %d attempts\n", i + 1, scores[i]);  // ← исправлено i+1
    }
    printf("____________________________\n");
}

int main() {
    srand(time(NULL));

    int highscores[10];
    int gamecount = 0;
    char playagain = 'д';

    ShowWelcome();

    while (playagain == 'д' || playagain == 'Д')
    {
        int difficulty;
        int maxNumber;

        printf("Выбери сложность:\n");
        printf(" 1. Easy (1-10)\n");
        printf(" 2. Mid (1-20)\n");
        printf(" 3. High (1-50)\n");
        printf("Your Choice: ");
        scanf("%d", &difficulty);

        switch (difficulty)
        {
            case 1: maxNumber = 10; break;
            case 2: maxNumber = 20; break;
            case 3: maxNumber = 50; break;
            default:
                printf("Выбрана средняя по умолчанию\n");
                maxNumber = 20;
        }

        int attempts = playGame(maxNumber);  // ← исправлено название переменной

        printf("\nТвой результат %d попыток!\n", attempts);

        // Проверка на рекорд до добавления
        int best = attempts;
        for (int i = 0; i < gamecount; i++)
        {
            if (highscores[i] < best)
                best = highscores[i];
        }

        if (gamecount < 10)
        {
            highscores[gamecount] = attempts;
            gamecount++;
            
            if (attempts == best && gamecount > 1)  // рекорд, если не первая игра
                printf("NEW RECORD! \n");
        }
        else
        {
            printf("\nТаблица рекордов заполнена\n");
        }  // ← добавлена закрывающая скобка

        showHighScores(highscores, gamecount);
        printf("\nСыграем еще раз? (д/н): ");
        scanf(" %c", &playagain);  // ← убран лишний пробел
        printf("\n");
    }

    printf("\nСпасибо за игру! До встречи\n");
    return 0;
}
