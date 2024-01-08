/*
  DMX_Master.ino - Example code for using the Conceptinetics DMX library
  Copyright (c) 2013 W.A. van der Meeren <danny@illogic.nl>.  All right reserved.

  This library is free software; you can redistribute it and/or

  modify it under the terms of the GNU Lesser General Public
  License as published by the Free Software Foundation; either
  version 3 of the License, or (at your option) any later version.
  This library is distributed in the hope that it will be useful,
  but WITHOUT ANY WARRANTY; without even the implied warranty of
  MERCHANTABILITY or FITNESS FOR A PARTICULAR PURPOSE.  See the GNU
  Lesser General Public License for more details.

  You should have received a copy of the GNU Lesser General Public
  License along with this library; if not, write to the Free Software
  Foundation, Inc., 51 Franklin St, Fifth Floor, Boston, MA  02110-1301  USA
*/


#include <Conceptinetics.h>


//
// CTC-DRA-13-1 ISOLATED DMX-RDM SHIELD JUMPER INSTRUCTIONS
//
// If you are using the above mentioned shield you should
// place the RXEN jumper towards pin number 2, this allows the
// master controller to put to iso shield into transmit
// (DMX Master) mode
//
//
// The !EN Jumper should be either placed in the G (GROUND)
// position to enable the shield circuitry
//   OR
// if one of the pins is selected the selected pin should be
// set to OUTPUT mode and set to LOGIC LOW in order for the
// shield to work
//


//
// The master will control 100 Channels (1-100)
//
// depending on the ammount of memory you have free you can choose
// to enlarge or schrink the ammount of channels (minimum is 1)
//
#define DMX_MASTER_CHANNELS   100

//
// Pin number to change read or write mode on the shield
//
#define RXEN_PIN                2


#define Start_Key A0     //  //START TRIGGER

#define triggerLed A4

// Configure a DMX master controller, the master controller
// will use the RXEN_PIN to control its write operation
// on the bus
DMX_Master        dmx_master ( DMX_MASTER_CHANNELS, RXEN_PIN );

// the setup routine runs once when you press reset:
void setup()
{
  pinMode(RXEN_PIN, OUTPUT);

  pinMode (triggerLed , OUTPUT);

  pinMode(Start_Key, INPUT_PULLUP);

  digitalWrite(triggerLed, HIGH);
  digitalWrite(RXEN_PIN , HIGH);

  // Enable DMX master interface and start transmitting
  dmx_master.enable ();
  


 
  
  dmx_master.setChannelValue ( 21,56); //LM 90 Light
  dmx_master.setChannelValue ( 22, 86);
  dmx_master.setChannelValue ( 23, 00);
  dmx_master.setChannelValue ( 24, 200);
  dmx_master.setChannelValue ( 25, 00);
  dmx_master.setChannelValue ( 26, 00); 
  dmx_master.setChannelValue ( 27, 00);
  dmx_master.setChannelValue ( 28, 255);
  dmx_master.setChannelValue ( 29, 00);
  dmx_master.setChannelValue ( 30, 00);

   
  dmx_master.setChannelValue ( 31,56); //LM 90 Light
  dmx_master.setChannelValue ( 32, 86);
  dmx_master.setChannelValue ( 33, 00);
  dmx_master.setChannelValue ( 34, 200);
  dmx_master.setChannelValue ( 35, 00);
  dmx_master.setChannelValue ( 36, 255); 
  dmx_master.setChannelValue ( 37, 00);
  dmx_master.setChannelValue ( 38, 00);
  dmx_master.setChannelValue ( 39, 00);
  dmx_master.setChannelValue ( 40, 00);

 
  dmx_master.setChannelValue ( 41,133 ); //LM 90 Light
  dmx_master.setChannelValue ( 42, 81);
  dmx_master.setChannelValue ( 43, 00);
  dmx_master.setChannelValue ( 44, 200);
  dmx_master.setChannelValue ( 45, 00);
  dmx_master.setChannelValue ( 46, 255); 
  dmx_master.setChannelValue ( 47, 00);
  dmx_master.setChannelValue ( 48, 00);
  dmx_master.setChannelValue ( 49, 00);
  dmx_master.setChannelValue ( 50, 00);


  dmx_master.setChannelValue ( 51,133 ); //LM 90 Light
  dmx_master.setChannelValue ( 52, 81);
  dmx_master.setChannelValue ( 53, 00);
  dmx_master.setChannelValue ( 54, 200);
  dmx_master.setChannelValue ( 55, 00);
  dmx_master.setChannelValue ( 56, 255); 
  dmx_master.setChannelValue ( 57, 00);
  dmx_master.setChannelValue ( 58, 00);
  dmx_master.setChannelValue ( 59, 00);
  dmx_master.setChannelValue ( 60, 00);

  dmx_master.setChannelValue ( 61,133 ); //LM 90 Light
  dmx_master.setChannelValue ( 62, 130);
  dmx_master.setChannelValue ( 63, 00);
  dmx_master.setChannelValue ( 64, 200);
  dmx_master.setChannelValue ( 65, 00);
  dmx_master.setChannelValue ( 66, 255); 
  dmx_master.setChannelValue ( 67, 00);
  dmx_master.setChannelValue ( 68, 00);
  dmx_master.setChannelValue ( 69, 00);
  dmx_master.setChannelValue ( 70, 00);

  dmx_master.setChannelValue ( 71,133 ); //LM 90 Light
  dmx_master.setChannelValue ( 72, 81);
  dmx_master.setChannelValue ( 73, 00);
  dmx_master.setChannelValue ( 74, 200);
  dmx_master.setChannelValue ( 75, 00);
  dmx_master.setChannelValue ( 76, 00); 
  dmx_master.setChannelValue ( 77, 00);
  dmx_master.setChannelValue ( 78, 255);
  dmx_master.setChannelValue ( 79, 00);
  dmx_master.setChannelValue ( 80, 00);

  dmx_master.setChannelValue ( 11,00 ); //smoke
  dmx_master.setChannelValue ( 1,00 ); //smoke
  

}


// the loop routine runs over and over again forever:
void loop()
{
  dmx_master.setChannelValue (28, 255); 
  dmx_master.setChannelValue ( 78, 255); 
  dmx_master.setChannelValue ( 11,00 ); //smoke
  dmx_master.setChannelValue ( 1,00 ); //smoke 
  static int dimmer_val;

  digitalWrite(triggerLed, HIGH);
  if ((digitalRead(Start_Key)) == 1 )
  {
    delay(100);
    if ((digitalRead(Start_Key)) == 1)
    delay(100);
    {
      digitalWrite(triggerLed, LOW);
      delay(1000);   //Cushion delay
      
     while (dimmer_val >= 0 )  // Fade out intencity
      {
        dmx_master.setChannelValue ( 28, dimmer_val);
        dmx_master.setChannelValue ( 78, dimmer_val);
        
        dimmer_val--;
        delay(12);     //3 sec Fade Out

      }
       delay(260000);
       
       dmx_master.setChannelValue (11, 200); //smoke
       delay(1000);
       dmx_master.setChannelValue (11, 00);

       delay(10000);
       
       dmx_master.setChannelValue (1, 200);//smoke
        delay(1000); 
       dmx_master.setChannelValue (1, 00);

        delay(194000);
      
      dimmer_val = 0;
      while (dimmer_val <= 255 )  // Fade in intencity
      {
        dmx_master.setChannelValue ( 28, dimmer_val);
        dmx_master.setChannelValue ( 78, dimmer_val);
        
        dimmer_val++;
        delay(12);     //3 sec Fade Out
      }
     
    

    }
  }
}
