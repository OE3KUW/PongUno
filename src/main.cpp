/***************************************************************************************
                                P o n g U n o
                                                                      қuran dec 2025
**************************************************************************************/
#include <avr/io.h>
#include <avr/interrupt.h>
#include <stdio.h>

#define TRUE                           1
#define FALSE                          0
#define HIGH                           1
#define LOW                            0
#define KEY_LEFT                       0x04   // PORT C:    .... .x..
#define KEY_RIGHT                      0x08   // PORT C:    .... x...
#define TIMER_START_VALUE              0xF63C // 63036
#define ONE_SEC                        100    // 1 sec = ONE_SEC x 10 msec
#define BOUD_RATE_9600                 103
#define printf                         myPrintf


volatile int flagL;
volatile int flagR;
volatile int flagOneSec;
volatile char recChar;
void serial_send(char c);
void writeText(const char * s);
void myPrintf(const char * s, ...);

volatile int watch;
int up;
int wait;
int go;
int points;
char text[20];

int main(void)
{
//  Setup:
	CLKPR = (1 << CLKPCE);               // unlock change
    CLKPR = 0;  
    DDRD = 0xfc;                         // xxxx xx..
    DDRC = 0x03;                         // .... ..xx
    PORTC |= KEY_LEFT;                   // internal pull-up-resistor left key
    PORTC |= KEY_RIGHT;                  // internal pull-up-resistor right key

    flagL = flagR = flagOneSec = FALSE;

    // Timer1 Interrupt: 10 ms
    TCCR1A = 0;                          // Normal mode
    TCCR1B = (1<<CS11) | (1<<CS10);      // Prescaler /64
    TIMSK1 = (1<<TOIE1);                 // Enable Timer1 Overflow Interrupt
    TCNT1 = (uint16_t)TIMER_START_VALUE; // Preload for 10 ms

    // UART:  frame format: 8 data, use 8-bit character sizes
    UCSR0B = (1 << RXCIE0) | (1 << RXEN0)  | (1 << TXEN0); 
    UCSR0C = (1 << UCSZ01) | (1 << UCSZ00); 
    UBRR0H = 0;
    UBRR0L = BOUD_RATE_9600;

    sei();

    PORTD = 0x0;
    watch = 0;
    up = TRUE; 
	wait = 50;
	points = 0;
	go = TRUE;

    serial_send('s');
    serial_send('t');
    serial_send('a');
    serial_send('r');
    serial_send('t');
    serial_send('!');
    serial_send('\n');

    printf("december 2025\n");
 
//  LOOP
    
    for(; go ;)
    {
        if (up)
        {

            printf("%d\n", points);
            // sprintf(text, "%d\n", points);writeText(text); 

			PORTD = 0x08;  watch = wait; while(watch);  
            PORTD = 0x10;  watch = wait; while(watch);  
            PORTD = 0x20;  watch = wait; while(watch);  
            PORTD = 0x40;  watch = wait; while(watch);  
            PORTD = 0x80;  watch = wait; 

		    flagR = FALSE; 
			go = FALSE;   
	  
			while(watch)
		    {
			   if (flagR) go = TRUE;
		    }  
    		points += 5; 
            up = FALSE; 
	    }
        else
        {
            printf("%d\n", points);
            // sprintf(text, "%d\n", points);writeText(text); 
  
			PORTD = 0x40;  watch = wait; while(watch);  
            PORTD = 0x20;  watch = wait; while(watch);  
            PORTD = 0x10;  watch = wait; while(watch);  
            PORTD = 0x08;  watch = wait; while(watch);  
            PORTD = 0x04;  watch = wait; 

			flagL = FALSE; 
			go = FALSE;   
		    
			while(watch)
		    {
			   if (flagL) go = TRUE;
		    }  
			points += 5; 
     		up = TRUE;
	
        }
    }

	PORTD = 0; 

	printf("-game over!-\n");
    //writeText("-game over!-\n");
	
    while(1);
    
    return 0;  
}

void serial_send(char c)
{
     while ((UCSR0A & (1<<UDRE0))==0);  // wait as long, as the last sending is finished!
     UDR0 = c;
}

void writeText(const char * s)
{
    const char * p = s; 

    while (*p != '\0') 
    {
        serial_send(*p);
        p++;
    }
}

void myPrintf(const char * s, ...) // varadische Parameter
{
va_list arg_ptr;
char text[256]; // 256 harte Grenze ... 

    va_start(arg_ptr, s); // lies alle Parameter nach s
    vsprintf(text, s, arg_ptr);
    va_end(arg_ptr); // räumt intern auf
    writeText((const char *)text);
}



ISR(TIMER1_OVF_vect)
{
    static int countOneSec = 0;
    static char lastKeyL = HIGH, newKeyL = HIGH;
    static char lastKeyR = HIGH, newKeyR = HIGH;

    TCNT1 = TIMER_START_VALUE; // alle 10 msec

    if (watch) watch--;
    
    countOneSec++;

    newKeyL = PINC & KEY_LEFT;  

    if ((newKeyL == LOW) && (lastKeyL != LOW)) { flagL = TRUE; } lastKeyL = newKeyL;

    newKeyR = PINC & KEY_RIGHT;  

    if ((newKeyR == LOW) && (lastKeyR != LOW)) { flagR = TRUE; } lastKeyR = newKeyR;

    if (countOneSec >= ONE_SEC)
    {
        countOneSec = 0; 
        flagOneSec = TRUE; 
    }

}


ISR(USART_TX_vect) // Senden abgeschlossen
{
    // do nothing
}

ISR(USART_RX_vect) // Empfang abgeschlossen
{
    recChar = UDR0;
    // if (recChar == 'x')   flag = TRUE;  falls wir später auch auf der Seriellen etwas empfangen wollen... 
}

