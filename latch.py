from gpiozero import OutputDevice, Button
from time import sleep

def trigger(gplock, gpfeedback):
    try:
            
        lock = OutputDevice(gplock)
        feedback = Button(gpfeedback, pull_up=True)
        print('Initial Lock Status: ', feedback.is_pressed)
        lock.on()
        
        sleep(3)
        lock.off()
    
        sleep(0.3)
        print("Lock status: ", feedback.is_pressed)  
        print('place latch in to show locked status')
        sleep(2)
        print("Lock status: ", feedback.is_pressed)
        return feedback.is_pressed
    finally:
        lock.off()
        lock.close()
        feedback.close()
    
#trigger(17, 27)
#trigger(22, 26)