/*
traffic light
*/
#include <unistd.h>
#include <stdint.h>
#define Switch_Data     *((uint32_t *)0x41220000)  // switches are the lower 12 bits


// Defines for Bank 0 (Bank 0 controal on-board stuff)
#define Bank0_Dir     	*((uint32_t *)0xE000A204)            //set each pin as input (0) or output(1)
#define Bank0_Enable    *((uint32_t *)0xE000A208)           // Enable output driver (has to be 1 to drive pin)
#define bank0_Input     *((uint32_t *)0xE000A060)          //Read current pin state 
#define Bank0_Output    *((uint32_t *)0xE000A040)         //write output vaues


// Defines for Bank 2 (Bank 2 is connted to PMOD headers pin connector used to connect boards so they can talk to each other)
#define Bank2_Dir     	*((uint32_t *)0xE000A284)            //set each pin as input (0) or output(1)
#define Bank2_Enable    *((uint32_t *)0xE000A288)           // Enable output driver (has to be 1 to drive pin)
#define Bank2_Input     *((uint32_t *)0xE000A068)          //Read current pin state
#define Bank2_Output     *((uint32_t *)0xE000A048)        //write output vaues




/*
PMODC pin 1  0x8000
PMODC pin 2  0x10000
PMODC pin 3  0x20000
PMODC pin 4  0x40000
PMODC pin 7  0x80000
PMODC pin 8  0x100000
PMODC pin 9  0x200000
PMODC pin 10 0x400000


***Color Coding For LEDS***
Blue LED --> 0x10000
Red LED --> 0x20000
Green LED --> 0x40000
Yellow LED -->   0x20000 | 0x40000   (Green LED | RED LED)
*/


int main(void)
    {
       uint32_t signal;
       
       
        Bank0_Dir = 0x70000; //0x 70000 = 0b 0111 0000 0000 0000 0000 set bit/pins 16, 17, 18 to an output I want to drive this bit myself
        Bank0_Enable = 0x70000; // enables us to drive bits we just set to outputs

        Bank2_Dir = 0x70000; //0x 70000 = 0b 0111 0000 0000 0000 0000 set bit/pins 16, 17, 18 to an output I want to drive this bit myself
        Bank2_Enable = 0x70000; // enables us to drive bits we just set to outputs


        while(1)
            {

                uint32_t tempSwitch = Switch_Data;

                if((tempSwitch &= 0x1 ))
                    {

                        /*Bank0_Dir = 0x70000; //0x 70000 = 0b 0111 0000 0000 0000 0000 set bit/pins 16, 17, 18 to an output I want to drive this bit myself
                        Bank0_Enable = 0x70000; // enables us to drive bits we just set to outputs

                        Bank2_Dir = 0x70000; //0x 70000 = 0b 0111 0000 0000 0000 0000 set bit/pins 16, 17, 18 to an output I want to drive this bit myself
                        Bank2_Enable = 0x70000; // enables us to drive bits we just set to outputs*/



                        // turns master red for 2 seconds 
                        Bank0_Output = 0x20000;
                        sleep(2);


                        //turns master green for two seconds and signals to slave stay red
                        Bank0_Output = 0x40000;
                        Bank2_Output = 0x20000;
                        sleep(2);



                        //turns master yellow for one second and signals to slave stay red
                        Bank0_Output =  0x20000 | 0x40000;
                        Bank2_Output = 0x20000;
                        sleep(1);



                        //turns master red for two seconds and signals to slave to stay red
                        Bank0_Output = 0x20000;
                        Bank2_Output = 0x20000;
                        sleep(2);


                        //keeps master red for two seconds and signals to turn green
                        Bank0_Output = 0x20000;
                        Bank2_Output = 0x40000;
                        sleep(2);

                        
                        //keeps master red for two seconds and signals slave to turn yellow
                        Bank0_Output = 0x20000;
                        Bank2_Output = 0x20000 | 0x40000;
                        sleep(2);


                        //keeps master red for two seconds and signals slave to turn red
                        Bank0_Output = 0x20000;
                        Bank2_Output = 0x20000;
                        sleep(2);

                    }
                else
                    {
                        signal = Bank2_Input;

                        // ANDS the signal its getting from the master with 0x70000 (0x70000 = 0b 0111 0000 0000 0000 0000) to see what color it needs to be 
                        if((signal & 0x700000) == 0x20000)
                            {
                                Bank0_Dir = 0x20000 ;
                                Bank0_Enable = 0x20000;
                                Bank0_Output = 0x20000;
                                //sleep(2);

                            }

                        // ANDS the signal its getting from the master with 0x70000 (0x70000 = 0b 0111 0000 0000 0000 0000) to see what color it needs to be 
                        else if((signal & (0x700000)) == 0x40000)
                            {
                                Bank0_Dir = 0x40000 ;
                                Bank0_Enable = 0x40000;
                                Bank0_Output = 0x40000;
                                //sleep(2);
                            }

                        // ANDS the signal its getting from the master with 0x70000 (0x70000 = 0b 0111 0000 0000 0000 0000) to see what color it needs to be 
                        else if((signal & (0x700000)) ==  (0x20000 | 0x40000))
                            {
                                Bank0_Dir = 0x20000 | 0x40000 ;
                                Bank0_Enable = 0x20000 | 0x40000;
                                Bank0_Output = 0x20000 | 0x40000;
                                //sleep(1);
                            }
                        
                        // ANDS the signal its getting from the master with 0x70000 (0x70000 = 0b 0111 0000 0000 0000 0000) to see what color it needs to be 
                        else
                            {
                                Bank0_Dir = 0x20000 ;
                                Bank0_Enable = 0x20000;
                                Bank0_Output = 0x20000;
                                //sleep(2);
                            }


                        
                    }
                   

            }       


        return 1; 
    }