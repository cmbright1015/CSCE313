//library to use altera i/o functions
#include "sys/alt_stdio.h"

//library to use altera variable types
#include "alt_types.h"

//library to get all hardware definitions
#include "system.h"

//library that has the definition of pio functions
#include "altera_avalon_pio_regs.h"

//C standard libraries
#include <stdio.h>
#include <time.h>
#include <unistd.h>
#include <stdlib.h>


#define pattern_BASE 0x21000
#define counter_base 0x21010
#define SYSTEM_MODES_BASE 0x21020
#define bcdin_base 0x21010
#define seg0_base 0x21070
#define seg1_base 0x21060
#define seg2_base 0x21050
#define seg3_base 0x21040
#define seg4_base 0x21030
#define spcont_base 0x21000


int intTo7SegBinary(int num) {
	int binary;
	switch(num) {
		case 0:
			binary = 0b1000000;
			break;
		case 1:
			binary = 0b1111001;
			break;
		case 2:
			binary = 0b0100100;
			break;
		case 3:
			binary = 0b0110000;
			break;
		case 4:
			binary = 0b0011001;
			break;
		case 5:
			binary = 0b0010010;
			break;
		case 6:
			binary = 0b0000010;
			break;
		case 7:
			binary = 0b1111000;
			break;
		case 8:
			binary = 0b0000000;
			break;
		case 9:
			binary = 0b0010000;
			break;
		case 0xA:
			binary = 0b0001000;
			break;
		case 0xB:
			binary = 0b0000011;
			break;
		case 0xC:
			binary = 0b1000110;
			break;
		case 0xD:
			binary = 0b0100001;
			break;
		case 0xE:
			binary = 0b0000110;
			break;
		case 0xF:
				binary = 0b0001110;
				break;
		default:

			return binary;
	}
	return binary;
}

int main()
{

  alt_putstr("Project2 - CSCE 313\n");


  // declare the mode variable as alt_u8 and initialize with 0x0
  alt_u8 modes = 0x00;

  // declare the counter variable as alt_u8 and initialize with 0x0
   alt_u8 counter = 0x00;

   int segBinary = 0x00;

  // declare the random variable as alt_u8 and initialize with 0x0
	alt_u8 random = 0x00;

	int SWITCHES = 0x00;
	alt_u8 speed_control = 0x00;





  // declare number of random patterns as int. You can initialize it with any number you wish
  int num_pattern = 10;
  int max_value = 255;
  int value;

  srand(time(NULL));


  /* Event loop never exits. */
  while (1) {

	// read the mode values from system_modes using the function: IORD_ALTERA_AVALON_PIO_DATA
	modes = IORD_ALTERA_AVALON_PIO_DATA(SYSTEM_MODES_BASE);

	IOWR_ALTERA_AVALON_PIO_DATA(seg0_base, 0x3FFFF);
	IOWR_ALTERA_AVALON_PIO_DATA(seg1_base, 0x3FFFF);
	IOWR_ALTERA_AVALON_PIO_DATA(seg2_base, 0x3FFFF);
	IOWR_ALTERA_AVALON_PIO_DATA(seg3_base, 0x3FFFF);
	IOWR_ALTERA_AVALON_PIO_DATA(seg4_base, 0x3FFFF);

	int speed_control = IORD_ALTERA_AVALON_PIO_DATA(spcont_base);
	int delay_time = (speed_control) ? 125000 : 300000;


	switch(modes) {

		case 0x0:

		IOWR_ALTERA_AVALON_PIO_DATA(pattern_BASE, 0x3FFFF);
		IOWR_ALTERA_AVALON_PIO_DATA(counter_base, 0xFF);

		modes = IORD_ALTERA_AVALON_PIO_DATA(SYSTEM_MODES_BASE);
		if(modes != 0x0) break;

		break;
		// check If the mode is 1 so all LEDs must light up
		case 0x1: //  project 1 BCD
			alt_putstr("LEDs light 2 \n");
			// Example to how light pattern_Base LEDs. Do the same to light other leds
			IOWR_ALTERA_AVALON_PIO_DATA(pattern_BASE, 0x3FFFF);
			IOWR_ALTERA_AVALON_PIO_DATA(counter_base, 0xFF);

			SWITCHES = IORD_ALTERA_AVALON_PIO_DATA(bcdin_base);
			segBinary = intTo7SegBinary(SWITCHES);
			IOWR_ALTERA_AVALON_PIO_DATA(seg4_base, segBinary);

			usleep(1000000);


			break;
		// check if the mode is 2 so system counter starts counting
		case 0x2:
			alt_putstr("System counter 2 \n");

			// First, reset all LEDs as shown in the example below
				IOWR_ALTERA_AVALON_PIO_DATA(pattern_BASE, 0x00);
				IOWR_ALTERA_AVALON_PIO_DATA(seg0_base, 0x00);

			// Counter starts counting from 0 (0x00) to 255 (0xFF)
			for(unsigned int i=0x00; i<10; i++){
				int leftDigit = intTo7SegBinary(i);
				IOWR_ALTERA_AVALON_PIO_DATA(seg1_base, leftDigit);

				// always keep checking If the mode values changed. If mode changes, break the loop. See the below code
					modes = IORD_ALTERA_AVALON_PIO_DATA(SYSTEM_MODES_BASE);

					if(modes != 0x2) break;

					for(unsigned int j=0x0; j<10; j++){
						//alt_putstr("\n");
						int rightDigit = intTo7SegBinary(j);
						IOWR_ALTERA_AVALON_PIO_DATA(seg0_base, rightDigit);

						modes = IORD_ALTERA_AVALON_PIO_DATA(SYSTEM_MODES_BASE);
						if(modes != 0x2) break;
						// time the display period of each counter value using usleep()
						speed_control = IORD_ALTERA_AVALON_PIO_DATA(spcont_base);
						delay_time = (speed_control) ? 125000 : 300000;
						usleep(delay_time); // time for 1 million micro seconds
					}

				// display the counter value onto the system-counter LEDs using IOWR_ALTERA_AVALON_PIO_DATA
				IOWR_ALTERA_AVALON_PIO_DATA(seg0_base, counter);

				// increment counter by 1
				counter= counter+0x1;




			}
			break;
		// check if the mode is 3 so random pattern starts
		case 0x3:

			alt_putstr("Random pattern 2 \n");

			// First, reset all LEDs as shown in the example below
			IOWR_ALTERA_AVALON_PIO_DATA(seg2_base, 0xFF);
			IOWR_ALTERA_AVALON_PIO_DATA(seg3_base, 0xFF);


				// always keep checking If the mode values changed. If mode changes, break the loop. (as code shown in mode=1 code)
				modes = IORD_ALTERA_AVALON_PIO_DATA(SYSTEM_MODES_BASE);
					if(modes != 0x3) break;

				// generate random pattern using rand() function
				random = rand() % 16;
				int rightDigit = intTo7SegBinary(random);
				// display the random value onto the random-pattern LEDs using IOWR_ALTERA_AVALON_PIO_DATA
				IOWR_ALTERA_AVALON_PIO_DATA(seg2_base, rightDigit);

				random = rand() % 16;
				int leftDigit = intTo7SegBinary(random);
				IOWR_ALTERA_AVALON_PIO_DATA(seg3_base, leftDigit);



				// time the display period of each counter value using usleep()
				usleep(delay_time); // time for 1 million micro seconds
			break;
		default:


			break;
	}
}
  return 0;
}
