#include <msp430.h>
#include "ADC.h"

#define MOTOR_A_DIR BIT5
#define MOTOR_B_DIR BIT1
#define MOTOR_A_PWM BIT4
#define MOTOR_B_PWM BIT2

volatile int period = 5;           // (period+1)*pwmfreq = timerfreq, PWM freq = 166.67 KHz, max of motor is 250KHz

volatile int fw_bw_speed = 2;
volatile int lt_rt_speed = 2;

volatile int donut_period = 100;
volatile int donut_speed_max = 80;
volatile int donut_speed_min = 20;

volatile unsigned int time_value = 0;

volatile int distthreshold = 500;

volatile int linethreshold = 200;

volatile unsigned short int adc_val = 0;

volatile int left = 0;

volatile int right = 0;

volatile unsigned int giveupcount = 0;

volatile int mode = 0;

void setMotorSpeed(int motorA_speed, int motorB_speed){
    //TA1CCR0 = period;
    TA1CCR1 = (motorA_speed);
    TA1CCR2 = (motorB_speed);
}

void stopMotors() {
    setMotorSpeed(0, 0);
}

void moveForward() {
    P2OUT |= MOTOR_A_DIR;
    P2OUT &= ~MOTOR_B_DIR;
    setMotorSpeed(fw_bw_speed, fw_bw_speed);
}

void moveBackward() {
    P2OUT &= ~MOTOR_A_DIR;
    P2OUT |= MOTOR_B_DIR;
    setMotorSpeed(fw_bw_speed, fw_bw_speed);
}


void turnLeft() {
    P2OUT &= ~MOTOR_A_DIR;
    P2OUT &= ~MOTOR_B_DIR;
    setMotorSpeed(lt_rt_speed, lt_rt_speed);
}


void turnRight() {
    P2OUT |= MOTOR_A_DIR;
    P2OUT |= MOTOR_B_DIR;
    setMotorSpeed(lt_rt_speed, lt_rt_speed);
}

void donutLeft() {
    P2OUT &= ~MOTOR_A_DIR;
    P2OUT &= ~MOTOR_B_DIR;
    setMotorSpeed(donut_speed_min, donut_speed_max);
    TA1CCR0 = donut_period;
}


void donutRight() {
    P2OUT |= MOTOR_A_DIR;
    P2OUT |= MOTOR_B_DIR;
    setMotorSpeed(donut_speed_max, donut_speed_min);
    TA1CCR0 = donut_period;
}


int main(void)
{
    WDTCTL = WDTPW | WDTHOLD;

    P2DIR |= MOTOR_A_DIR | MOTOR_B_DIR | MOTOR_A_PWM | MOTOR_B_PWM;

    P2SEL |= MOTOR_B_PWM;
    P2SEL |= MOTOR_A_PWM;

    P2SEL2 &= ~MOTOR_B_PWM;
    P2SEL2 &= ~MOTOR_A_PWM;

    BCSCTL1= CALBC1_1MHZ;
    DCOCTL= CALDCO_1MHZ;

    TA1CCR0 = period;
    TA1CCTL1 |= OUTMOD_7;
    TA1CCTL2 |= OUTMOD_7;
    TA1CTL = (TASSEL_2 | ID_3 | MC_1);

    //P1SEL &= ~(BIT1);
    P1DIR &= ~BIT1;
    P1REN |= BIT1;
    P1OUT |= BIT1;

    P1DIR |= BIT0;

    //P1SEL &= ~(BIT7);
    P1DIR &= ~BIT7;
    P1REN |= BIT7;
    P1OUT |= BIT7;

    //P1SEL &= ~(BIT6);
    P1DIR |= BIT6;

    //P1SEL &= ~(BIT4);
    P1DIR &= ~BIT4;
    P1REN |= BIT4;
    P1OUT |= BIT4;

    TA0CTL = 0|(TASSEL_2 | ID_1);
    TA0CTL |= MC_1;
    TA0CTL |= TAIE;
    TA0CCR0 = 50000;

    P2SEL  &= ~BIT0;
    P2SEL2 &= ~BIT0;

    P2DIR &= ~BIT0;
    P2REN |= BIT0;
    P2OUT &= ~BIT0;

    P1DIR |= BIT0;
    P1DIR |= BIT6;

    P1OUT &= ~BIT0;
    P1OUT &= ~BIT6;

    P1SEL  &= ~(BIT1 | BIT2 | BIT3 | BIT5);
    P1SEL2 &= ~(BIT1 | BIT2 | BIT3 | BIT5);

    P1DIR &= ~(BIT1 | BIT2 | BIT3 | BIT5);
    P1REN |= (BIT1 | BIT2 | BIT3 | BIT5);
    P1OUT &= ~(BIT1 | BIT2 | BIT3 | BIT5);

    P2SEL  &= ~(BIT6 | BIT3);
    P2SEL2 &= ~(BIT6 | BIT3);

    P2DIR &= ~(BIT6 | BIT3);
    P2REN |= (BIT6 | BIT3);
    P2OUT &= ~(BIT6 | BIT3);


    ADC_init();

    __enable_interrupt();

    while (1) {

        // Check mode whether MANUAL or AUTONOMoUS

        if ((P2IN & BIT0) == BIT0) {
            __delay_cycles(20000);
            if ((P2IN & BIT0) == BIT0) {
                mode = 1;
            } else {
                mode = 0;
            }
        } else {
            mode = 0;
        }


        if(mode == 1) { /* Manual control from ESP32*/

             if ((P1IN & BIT1) == BIT1) {
                 __delay_cycles(20000);
                 if ((P1IN & BIT1) == BIT1) {
                     P1OUT ^= BIT0;
                     moveForward();
                     __delay_cycles(100000);
                     stopMotors();
                 }
             }

             if ((P1IN & BIT2) == BIT2) {
                 __delay_cycles(20000);
                 if ((P1IN & BIT2) == BIT2) {
                     P1OUT ^= BIT0;
                     moveBackward();
                     __delay_cycles(100000);
                     stopMotors();
                 }
             }

             if ((P1IN & BIT3) == BIT3) {
                 __delay_cycles(20000);
                 if ((P1IN & BIT3) == BIT3) {
                     P1OUT ^= BIT6;
                     turnLeft();
                     __delay_cycles(20000);
                     stopMotors();
                 }
             }

             if ((P1IN & BIT5) == BIT5) {
                 __delay_cycles(20000);
                 if ((P1IN & BIT5) == BIT5) {
                     P1OUT ^= BIT6;
                     turnRight();
                     __delay_cycles(20000);
                     stopMotors();
                 }
             }


             /* Make Donuts on the right side
             if ((P2IN & BIT3) == BIT3) {
                 __delay_cycles(20000);
                 if ((P2IN & BIT3) == BIT3) {
                     donutRight();
                     __delay_cycles(20000);
                     stopMotors();
                 }
             }
             */

             /* Make Donuts on the left side
             if ((P2IN & BIT6) == BIT6) {
                 __delay_cycles(20000);
                 if ((P2IN & BIT6) == BIT6) {
                     donutLeft();
                     __delay_cycles(100000);
                     stopMotors();
                 }
             }
             */


         } else {   /* Autonomous self control mode */


            ADC_Demarrer_conversion(7);
            adc_val = ADC_Lire_resultat();
            if(adc_val < linethreshold) {
              P1OUT |= BIT6;
              left = 0;
            } else {
              P1OUT &= ~BIT6;
              left = 1;
            }

            ADC_Demarrer_conversion(4);
            adc_val = ADC_Lire_resultat();
            if(adc_val < linethreshold) {
              P1OUT |= BIT0;
              right = 0;
            } else {
              P1OUT &= ~BIT0;
              right = 1;
            }

            //__delay_cycles(50000);

            if ((P1IN & BIT1) == 0x00) {
                __delay_cycles(20000);
                if ((P1IN & BIT1) == 0x00) {
                    //P1OUT &= ~BIT0;
                    //P1OUT &= ~BIT6;
                    continue;
                }
            }

            if(left == 0 && right == 0) {
              moveForward();
              __delay_cycles(2000);
              stopMotors();
              giveupcount = 0;
            } else if(left == 1 && right == 0) {
                  turnLeft();
                  __delay_cycles(1000);
                  stopMotors();
                  giveupcount = 0;
            } else if(left == 0 && right == 1) {
                  turnRight();
                  __delay_cycles(1000);
                  stopMotors();
                  giveupcount = 0;
            } else {
                if(giveupcount >= 10000) {
                    continue;
                } else {
                    turnRight();
                    __delay_cycles(200);
                    stopMotors();
                    giveupcount++;
                }
            }
         }


    }
}


#pragma vector=TIMER0_A1_VECTOR
__interrupt void ma_fnc_timer(void) {
    TA0CTL &= ~TAIFG;
        time_value += 1;
}

