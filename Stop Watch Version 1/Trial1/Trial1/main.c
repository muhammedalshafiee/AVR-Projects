/*
 * Trial1.c
 *
 * Created: 10/16/2022 4:51:52 PM
 * Author : Muhammed
 */ 

/*
 * TRAIL.c
 *
 *  Created on: Oct 16, 2022
 *      Author: Muhammed
 */


#include <avr/io.h>
#include <avr/interrupt.h>
#define RESUME_TIMER0 TCCR0 |=(1<<CS02) | (1<<CS00)
#define STOP_TIMER0   TCCR0 = 0x08;
#define CLEAR_TIMER0  TCNT0 = 0;
unsigned  char counter = 0;
unsigned  char first_digit = 0;

ISR(TIMER0_COMP_vect){
	counter++;
	if(counter == 4){
		if((PORTA & 0x0F) != 9)
		{
			
			first_digit++;
			PORTA = (PORTA & 0xF0) | (first_digit & 0x0F);
		}
		else 
		{
			first_digit = 0;
			PORTA = (PORTA & 0xF0) | (first_digit & 0x0F);
		}
	counter = 0;
}
}

ISR(INT0_vect){
	PORTC ^=(1<<PC0);
	CLEAR_TIMER0;
	first_digit = 0;
	PORTA = (PORTA & 0xF0) | (first_digit & 0x0F);
}

ISR(INT1_vect){
	STOP_TIMER0;
	PORTC ^=(1<<PC1);
}

ISR(INT2_vect){
	PORTC ^=(1<<PC2);
	RESUME_TIMER0;
}

void TIMER0_CTC_mode_init(void){
/*	Frequency_CPU is 1 Mhz using prescaler the tick time for the timer will Tt=1024/(1*10^6) = 1.024*10^-3 
	which means the Tick time will be 1.024 Milli second and overflow will occur each 0.256 quarter a second
	Using CTC 250 = 0.25 second each 4 interrupts will have a second	 */
	TCNT0 = 0;
	OCR0 = 250 ;
	/* Configure timer0 control register
	* 1. Non PWM mode FOC0=1
	* 2. CTC Mode WGM01=1 & WGM00=0
	* 3. No need for OC0 in this example so COM00=0 & COM01=0
	* 4. clock = F_CPU/1024 CS00=1 CS01=0 CS02=1
	*/

TCCR0 |= (1<<FOC0) | (1<<WGM01) | (1<<CS02) | (1<<CS00);
TIMSK |= (1<<OCIE0); // ENABLE OUTPUT Compare Match Interrupt Enable ;
SREG  |= (1<< 7); // Enable I-BIT
}

void INT0_init(void){ // RESET THE STOP WATCH
	SREG 	&= (~(1<<7)); // Disable the I-Bit(Global Enable interrupt bit)
	DDRD 	&= (~(1<<PD2)); // Input
	PORTD 	|= (1<<PD2); // Internal Pull Up
	GICR 	|=(1<<INT0); // General Interrupt Control Register
	MCUCR  	|=(1<<ISC01); // MicroController Unit Control Register (Falling Edge)
	SREG    |=(1<<7); // Enable the I-Bit(Global Enable interrupt bit)
}

/* External INT1 enable and configuration function */
void INT1_init(void){ // PAUSE THE STOP WATCH
	SREG 	&= (~(1<<7)); // Disable interrupts by clearing I-bit
	DDRD 	&= (~(1<<PD3)); //Configure INT1/PD3 as input pin
	GICR 	|=(1<<INT1); // Enable external interrupt pin INT1 (General Interrupt Control Register)
	MCUCR  	|=(1<<ISC10) | (1<<ISC11); // Trigger INT1 with the Raising edge (MicroController Unit Control Register (Raising Edge))
	SREG    |=(1<<7); // Enable interrupts by setting I-bit(Global Enable interrupt bit)
}

/* External INT2 enable and configuration function */
void INT2_init(void){// Resume Stop Watch
	SREG 	&= (~(1<<7)); // Disable the I-Bit(Global Enable interrupt bit)
	DDRB 	&= (~(1<<PB2)); // Input
	PORTB 	|= (1<<PB2); // Internal Pull Up
	GICR 	|=(1<<INT2); // General Interrupt Control Register
	MCUCSR  &= (~(1<<ISC2)); // MicroController Unit Control and Status Register (Falling Edge)
	SREG    |=(1<<7); // Enable the I-Bit(Global Enable interrupt bit)
}



int main(){
 	DDRC  = 0xFF;
 	DDRA  = 0xFF;
 	PORTA = 0x00;
 	PORTC = 0x80;
	INT0_init();
	INT1_init();
	INT2_init();
	TIMER0_CTC_mode_init();
	 while(1){
		 
	PORTC |=(1<<PC7);
	
	}
}
