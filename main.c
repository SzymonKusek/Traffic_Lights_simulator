#include <stdio.h>
#include <stdlib.h>
#include <math.h>
#include <ctype.h>
#include <locale.h>
#include <time.h>
#include <Windows.h>
#include <string.h>

// --------------------------------------------------------------------------------------------------------------------------
void zmiana_koloru (int id_koloru);
// --------------------------------------------------------------------------------------------------------------------------
typedef enum
{
	STATE_RED,         // STAN = 0
	STATE_RED_YELLOW,  // STAN = 1
	STATE_GREEN,       // STAN = 2
	STATE_YELLOW       // STAN = 3
} TrafficState;
// --------------------------------------------------------------------------------------------------------------------------
void clear_screen ();
void wait_seconds(int seconds);
void draw_traffic_light(TrafficState state);

int main(void)
{
	setlocale(LC_ALL, "");
	srand((unsigned)time(NULL));

    // Startujemy od czerwonego
    TrafficState currentState = STATE_RED;

    printf("Uruchamianie sterownika sygnalizacji...\n");
    wait_seconds(1);

    while (1) 
    {
        // 1. Rysuj
        draw_traffic_light(currentState);

        // 2. Maszyna Stanów
        switch (currentState) 
        {
        case STATE_RED:
            wait_seconds(3);
            currentState = STATE_RED_YELLOW;
            break;

        case STATE_RED_YELLOW:
            wait_seconds(1);
            currentState = STATE_GREEN;
            break;

        case STATE_GREEN:
            wait_seconds(4);
            currentState = STATE_YELLOW;
            break;

        case STATE_YELLOW:
            wait_seconds(1);
            currentState = STATE_RED;
            break;
        }
    }

    return 0;
}
// --------------------------------------------------------------------------------------------------------------------------
void zmiana_koloru (int id_koloru) // Zmiana koloru tekstu
{
	HANDLE uchwyt = GetStdHandle(STD_OUTPUT_HANDLE);
	SetConsoleTextAttribute(uchwyt, id_koloru);
}
// --------------------------------------------------------------------------------------------------------------------------
void clear_screen () // Czyszczenie ekranu
{
	system("cls");
}

void wait_seconds (int seconds) // Funkcja czekaj¹ca (w sekundach)
{
	Sleep(seconds * 1000);
}

void draw_traffic_light (TrafficState state) 
{
    clear_screen();

    zmiana_koloru(7);
    printf ("=== SYSTEM STEROWANIA RUCHEM ===\n\n");

    // Rysowanie CZERWONEGO (Kod 12 = czerwony)
    if (state == STATE_RED || state == STATE_RED_YELLOW) 
    {
        printf ("  [ ");
        zmiana_koloru(12);
        printf (" O ");
        zmiana_koloru(7);  
        printf (" ]  STOP\n");
    }
    else 
    {
        printf ("  [     ] \n");
    }

    // Rysowanie ¯Ó£TEGO (Kod 14 = ¿ó³ty)
    if (state == STATE_YELLOW || state == STATE_RED_YELLOW) 
    {
        printf("  [ ");
        zmiana_koloru(14); 
        printf(" O ");
        zmiana_koloru(7);
        printf(" ]  UWAGA\n");
    }
    else 
    {
        printf("  [     ] \n");
    }

    // Rysowanie ZIELONEGO (Kod 10 = zielony)
    if (state == STATE_GREEN) 
    {
        printf("  [ ");
        zmiana_koloru(10); // W³¹czamy ZIELONY
        printf(" O ");
        zmiana_koloru(7);  // Wracamy do normy
        printf(" ]  JEDZ\n");
    }
    else 
    {
        printf("  [     ] \n");
    }

    printf("\n================================\n");
    printf("Debug: Stan ID = %d\n", state);
}