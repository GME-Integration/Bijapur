#!/usr/bin/env python3

#https://github.com/rm-hull/luma.examples website to install luma module
#pip3 install luma.core
#pip3 install luma.oled

#------------Guardian media and Entertainment--------------#
import subprocess
from subprocess import Popen
import os
import time
import sys
import RPi.GPIO as GPIO
from time import sleep
import socket
from time import sleep
from luma.core.interface.serial import i2c, spi, pcf8574
from luma.core.interface.parallel import bitbang_6800
from luma.core.render import canvas
from luma.oled.device import ssd1306, ssd1309, ssd1325, ssd1331, sh1106, ws0010

serial = i2c(port=1, address=0x3C)

# substitute ssd1331(...) or sh1106(...) below if using that device
device = sh1106(serial)

GPIO.setmode(GPIO.BOARD)
GPIO.setwarnings(False)

GPIO.setup(36, GPIO.IN, pull_up_down=GPIO.PUD_UP)	#start button or video 
GPIO.setup(32, GPIO.IN, pull_up_down=GPIO.PUD_UP)	#stop button
GPIO.setup(26, GPIO.IN, pull_up_down=GPIO.PUD_UP)	#Shutdown
#GPIO.setup(33, GPIO.OUT)

GPIO.setwarnings(False)
ip_flag= False
no_ip_flag=False

while True:
        try:
            s = socket.socket(socket.AF_INET, socket.SOCK_DGRAM)
            s.connect(("8.8.8.8", 80))
            IP=s.getsockname()[0]
            with canvas(device) as draw:
                draw.rectangle(device.bounding_box, outline="white", fill="black")
                draw.text((5,5),"Guardian Media Pune" , fill="white")
                draw.text((5,20),"Rajgad Master" , fill="white")
                draw.text((5,35),"IP : " + str(IP) , fill="white")
                draw.text((5,50),"Awaiting Trigger..." , fill="white")
            if (IP):
                ip_flag=True

        except:
            with canvas(device) as draw:
                draw.rectangle(device.bounding_box, outline="white", fill="black")
                draw.text((5,5),"Guardian Media Pune" , fill="white")
                draw.text((5,20),"Rajgad Master" , fill="white")
                draw.text((5,35),"WLAN Not Available" , fill="white")
                draw.text((5,50),"Awaiting Trigger..." , fill="white")
            no_ip_flag=True

        if(ip_flag==True):
            if(GPIO.input(36) == GPIO.LOW):              # GPIO 33 for triggering the video
                sleep(0.3)
                if(GPIO.input(36) == GPIO.LOW):
                            with canvas(device) as draw:
                                draw.rectangle(device.bounding_box, outline="white", fill="black")
                                draw.text((5,5),"Guardian Media Pune" , fill="white")
                                draw.text((5,20),"Rajgad Master" , fill="white")
                                draw.text((5,35),"IP : " + str(IP) , fill="white")
                                draw.text((5,50),"Now Playing..." , fill="white")
                            subprocess.call(['omxplayer-sync','-mbuv','/home/pi/video.mp4'])

            elif(GPIO.input(32) == GPIO.LOW):   # GPIO 37 to STOP the video
                print("Stop")
                os.system('killall omxplayer.bin')
                with canvas(device) as draw:
                    draw.rectangle(device.bounding_box, outline="white", fill="black")
                    draw.text((5,5),"Guardian Media Pune" , fill="white")
                    draw.text((5,20),"Rajgad Master" , fill="white")
                    draw.text((5,35),"IP : " + str(IP) , fill="white")
                    draw.text((5,50),"Awaiting Trigger..." , fill="white")

            elif(GPIO.input(26) == GPIO.LOW):    # GPIO 33 to shutdown the Player
                with canvas(device) as draw:
                    draw.rectangle(device.bounding_box, outline="white", fill="black")
                    draw.text((5,5),"Rajgad Master" , fill="white")
                    draw.text((5,20)," PLAYER OFF..." , fill="white")
                    draw.text((5,35)," Recycle Power to",fill="white")
                    draw.text((5,50)," Turn ON" , fill="white")
                sleep(5)
                subprocess.call(['sudo','shutdown','-h','now'])

        if (no_ip_flag==True):
            if(GPIO.input(36) == GPIO.LOW):              # GPIO 33 for triggering the video
                sleep(0.3)
                if(GPIO.input(36) == GPIO.LOW):
                    with canvas(device) as draw:
                        draw.rectangle(device.bounding_box, outline="white", fill="black")
                        draw.text((5,5),"Guardian Media Pune" , fill="white")
                        draw.text((5,20),"Rajgad Master" , fill="white")
                        draw.text((5,35),"WLAN Not Available" , fill="white")
                        draw.text((5,50),"Now Playing..." , fill="white")
                    subprocess.call(['omxplayer-sync','-mbuv','/home/pi/video.mp4'])
                    
            elif(GPIO.input(32) == GPIO.LOW):   # GPIO 37 to STOP the video
                print("Stop")
                os.system('killall omxplayer.bin')
                with canvas(device) as draw:
                    draw.rectangle(device.bounding_box, outline="white", fill="black")
                    draw.text((5,5),"Guardian Media Pune" , fill="white")
                    draw.text((5,20),"Rajgad Master" , fill="white")
                    draw.text((5,35),"WLAN Not Available" , fill="white")
                    draw.text((5,50),"Awaiting Trigger..." , fill="white")

            elif(GPIO.input(26) == GPIO.LOW):    # GPIO 33 to shutdown the Player
                with canvas(device) as draw:
                    draw.rectangle(device.bounding_box, outline="white", fill="black")
                    draw.text((5,5),"Rajgad Master" , fill="white")
                    draw.text((5,20)," PLAYER OFF..." , fill="white")
                    draw.text((5,35)," Recycle Power to",fill="white")
                    draw.text((5,50)," Turn ON" , fill="white")
                sleep(5)
                subprocess.call(['sudo','shutdown','-h','now'])

