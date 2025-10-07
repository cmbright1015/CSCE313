
#include "sys/alt_stdio.h"
#include "sys/alt_driver.h"
#include "alt_types.h"
#include "altera_avalon_pio_regs.h"
#include "system.h"
#include <math.h>
#include <sys/alt_alarm.h>
#include "myfile.h"
#include <stdio.h>
#include <sys/alt_alarm.h>
#include <altera_avalon_mutex.h>
#include <io.h>
#define ALT_CPU_CPU_ID_VALUE 0x00000001


// add the pixel buffer dma as shown in no.5 of the software requirements in the assignment sheet
#include <altera_up_avalon_video_pixel_buffer_dma.h>

#include <math.h> // make sure this is at the top

alt_up_pixel_buffer_dma_dev *my_pixel_buffer;

void rotate_image(alt_up_pixel_buffer_dma_dev *my_pixel_buffer, int row_size, int col_size, double theta_deg) { double theta = (theta_deg * M_PI) / 180.0; int center_row = row_size / 2; int center_col = col_size / 2;

for (int i = 0; i < row_size; ++i) {
    for (int j = 0; j < col_size; ++j) {
        //  center it
        double shifted_row = i - center_row;
        double shifted_col = j - center_col;

        // rotation
        int new_row = round(shifted_row * cos(theta) - shifted_col * sin(theta) + center_row);
        int new_col = round(shifted_row * sin(theta) + shifted_col * cos(theta) + center_col);

        // bounds
        if (new_row >= 0 && new_row < row_size && new_col >= 0 && new_col < col_size) {
            int color = (myimage[(i * 320 * 3 + j * 3 + 2)]) +
                        (myimage[(i * 320 * 3 + j * 3 + 1)] << 8) +
                        (myimage[(i * 320 * 3 + j * 3 + 0)] << 16);

            alt_up_pixel_buffer_dma_draw(my_pixel_buffer, color, new_col, new_row);
        }
    }
}
}


void __attribute__ ((noinline)) pixel_code (int i, int j){ //__attribute__ ((noinline))

	double theta;
	double original_row, original_col;
	int row_size;
	int col_size;
	int center_row = row_size / 2;
	int center_col = col_size / 2;
	double shifted_row = i - center_row;
	double shifted_col = j - center_col;

	        // rotation
	        int new_row = round(shifted_row * cos(theta) - shifted_col * sin(theta) + center_row);
	        int new_col = round(shifted_row * sin(theta) + shifted_col * cos(theta) + center_col);

	        // bounds
	        if (new_row >= 0 && new_row < row_size && new_col >= 0 && new_col < col_size) {
	            int color = (myimage[(i * 320 * 3 + j * 3 + 2)]) +
	                        (myimage[(i * 320 * 3 + j * 3 + 1)] << 8) +
	                        (myimage[(i * 320 * 3 + j * 3 + 0)] << 16);

	            alt_up_pixel_buffer_dma_draw(my_pixel_buffer, color, new_col, new_row);
	        }
}

void barrier () {
	// counters are declared as pointer to point to the onchip locations
	// That means updated these locations will be using this pointer
	volatile alt_u32 *counters = 0x20000;
	int i,count;
	alt_mutex_dev *my_mutex;
	alt_u32 cpuid;
	cpuid = ALT_CPU_CPU_ID_VALUE; // or
	__builtin_rdctl(5);
	my_mutex = altera_avalon_mutex_open("/dev/mutex_0");
	if (!my_mutex) {
		alt_printf("error opening mutex");
		return;
	}
	for (i=0;i<2;i++) {
		if (i!=cpuid) {
				altera_avalon_mutex_lock(my_mutex, 1);
				// to read the counter value from the onchip memory
				count = IORD_32DIRECT(&counters[i],0);
				count++;
				// to write the new counter value to the onchip memory
				IOWR_32DIRECT(&counters[i],0,count);
				altera_avalon_mutex_unlock(my_mutex);
		}
	}
	do {
		// processor keeps checking if its counter is incremented by any other
		count = IORD_32DIRECT(&counters[cpuid],0);
	} while (count != 2-1);
		// if the cpu counter is incremented, the operation resumes
		altera_avalon_mutex_lock(my_mutex, 1);
		IOWR_32DIRECT(&counters[cpuid],0,0);
		altera_avalon_mutex_unlock(my_mutex);
		altera_avalon_mutex_close(my_mutex);
	}





void frame_function (){
	// frame code
	// for loop that rotates over image rows
		for (int i = 0; i < 240; i+=2) {
	// for loop that rotates over image cols
			for (int j = 0; j < 360; j++) {

				pixel_code(i,j);
}
		}
	// End frame code
	}




int main()
{


  // declare the mode variable as alt_u8 and initialize with 0
 alt_u8 mode = 0x00;

 int row_size = 240;
 int col_size = 320;


  // Read pixel buffer (go to no.6 of software requirements in the assignment sheet)
 my_pixel_buffer = alt_up_pixel_buffer_dma_open_dev("/dev/dma_buffer");


  // Check if the pixel array contains the image (go to no.7 of software requirements in the assignment sheet)
  if(!my_pixel_buffer) printf("Error opening pixel buffer\n");

 // Clear the screen (go to no.8 of software requirements in the assignment sheet)
 alt_up_pixel_buffer_dma_clear_screen(my_pixel_buffer,0);


  while(1) {

  // Read the mode value using IORD_ALTERA_AVALON_PIO_DATA();
		//mode = IORD_ALTERA_AVALON_PIO_DATA(SYSTEM_MODES_BASE);


 	// check the mode value. if mode is 0.

    	//Clear the screen (go to no.8 of software requirements in the assignment sheet)
    	    alt_up_pixel_buffer_dma_clear_screen(my_pixel_buffer,0);
    	printf("Mode 3 ");
        	double angles[] = {0, 90, 180, 270};
        	for (int i = 0; i < 4; ++i) {
        		int ticks_per_second, ticks_start, ticks_end, frame_ticks;
				unsigned long long duration;
				ticks_per_second = alt_ticks_per_second();
				ticks_start = alt_nticks();
        	    rotate_image(my_pixel_buffer, row_size, col_size, angles[i]);
        	  	ticks_end = alt_nticks();
        	  	frame_ticks = ticks_end - ticks_start;
        	  	duration = (unsigned long long) frame_ticks / (unsigned long long) ticks_per_second;
        	  	printf("Total duration %llu seconds \n\n", duration);

        	  	barrier();
        	  	frame_function();

        	    usleep(1000000);
        	  //  if (mode != 0x03)
        	    //    break;
        	   alt_up_pixel_buffer_dma_clear_screen(my_pixel_buffer, 0);

        	}



        }
  return 0;
       }
