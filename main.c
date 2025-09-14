/*****************************************************************************/
/*                                                                           */
/* FILENAME                                                                  */
/* 	 main.c                                                                  */
/*                                                                           */
/* DESCRIPTION                                                               */
/*  Getting started with CCS and the TMS320C5515 USB Stick                   */
/*                                                                           */
/*****************************************************************************/

#include "stdio.h"
#include "usbstk5515.h"
#include "aic3204.h"
#include "PLL.h"
#include "stereo.h"

Int16 x_left;
Int16 x_right;
Int16 y_left;
Int16 y_right;
Int16 x, y;
long temp;

#define SAMPLES_PER_SECOND 8000      // sampling frequency in Hz
#define GAIN_IN_dB 0                 // ADC gain in dB
unsigned long int i = 0;

//#define SECTION_1 // enable this line if working on section 1
//#define SECTION_2 // enable this line if working on section 2
//#define SECTION_3 // enable this line if working on section 3
#define SECTION_4 // enable this line if working on section 4
// enable only one of these sections at a time

/* ------------------------------------------------------------------------ *
 *                                                                          *
 *  main( )                                                                 *
 *                                                                          *
 * ------------------------------------------------------------------------ */

#ifdef SECTION_1
Int16 x_1=0;
Int16 x_2 = 0, x_3 = 0, x_4 = 0;
Int16 b0 = 32767, b4 = 22938; // b coefficients
#endif

#ifdef SECTION_2
Int16 y_1=0;;
Int16 b0 = 20021, a4 = -12747;; // b coefficients
#endif

#ifdef SECTION_3
Int16 y_1=0;
Int16 x_1=0;
Int16 b1 = -15043, a1 = -15043, b0 = 15043; // b coefficients
#endif

#ifdef SECTION_4
Int16 x_1=0, x_2=0, x_3=0, x_4=0, x_5=0, x_6=0, x_7=0;
Int16 b0 = 4096, b1 = 4096,b2 = 4096,b3 = 4096,b4 = 4096,b5 = 4096,b6 = 4096,b7 = 4096; // b coefficients
#endif


void main( void ) {
    USBSTK5515_init( );
    pll_frequency_setup(100);
    aic3204_hardware_init();
    aic3204_init();
    set_sampling_frequency_and_gain(SAMPLES_PER_SECOND, GAIN_IN_dB);
    
    for ( i = 0; i < SAMPLES_PER_SECOND * 600L ; i++ ) {
        aic3204_codec_read(&x_left, &x_right);
        x = stereo_to_mono(x_left, x_right);

        #ifdef SECTION_1
        temp = ((long)x*b0>>15) + ((long)x_4*b4>>15);
        y = (int)temp; // typecast result back into a 16-bit integer


        x_4 = x_3;
        x_3 = x_2;
        x_2 = x_1;
        x_1 = x;

        y_left = y; // send filter output to the left channel
        y_right = y; // send filter input to the right channel
        #endif

        #ifdef SECTION_2
        temp = ((long)x*b0>>15) - ((long)y_1*a4>>15);
                y = (int)temp; // typecast result back into a 16-bit integer


                y_1 = y;

                y_left = y; // send filter output to the left channel
                y_right = y; // send filter input to the right channel
        #endif

        #ifdef SECTION_3
                temp = ((long)x*b0>>15) + ((long)x_1*b1>>15) - ((long)y_1*a1>>15);
                                y = (int)temp; // typecast result back into a 16-bit integer


                                y_1 = y;
                                x_1 = x;

                                y_left = y; // send filter output to the left channel
                                y_right = y; // send filter input to the right channel
        #endif

        #ifdef SECTION_4
                                temp = ((long)x*b0>>15) + ((long)x_1*b1>>15)+ ((long)x_2*b2>>15)+ ((long)x_3*b3>>15)+ ((long)x_4*b4>>15)+ ((long)x_5*b5>>15)+ ((long)x_6*b6>>15)+ ((long)x_7*b7>>15);
                                                y = (int)temp; // typecast result back into a


                                                x_7 = x_6;
                                                x_6 = x_5;
                                                x_5 = x_4;
                                                x_4 = x_3;
                                                x_3 = x_2;
                                                x_2 = x_1;
                                                x_1 = x;

                                                y_left = y; // send filter output to the left channel
                                                y_right = y; // send filter input to the right channel
        #endif

        aic3204_codec_write(y_left, y_right);
    }
    // place exit block here
}
