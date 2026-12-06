#include <Arduino.h>
#include "wifi_handler.h"

TaskHandle_t proccess_handler{NULL};
TaskHandle_t mqtt_handler{NULL};

//function definition
void task_mqtt_rtos(void *data_pass);
void task_proccess_rtos(void *data_pass);


wifi_mqtt_handler my_mqtt;
void setup() {
  
  Serial.begin(9600);

  Serial.println();
  Serial.println("TEST CONNECT WIFI VIA STATIC IP");
  if(!my_mqtt. mqtt_handler_init()){
    Serial.println("koneksi berhasil dengan ip");
    Serial.println(WiFi.localIP());
  }

  



  /*
  ====================================
  RTOS INIT 
  ====================================
  */
 xTaskCreatePinnedToCore(task_mqtt_rtos,"mqtt_rtos_master",4096,NULL,10,&mqtt_handler,1);
 xTaskCreatePinnedToCore(task_proccess_rtos,"mqtt_rtos_proccess",4096,NULL,8,&proccess_handler,0);
 

}

void loop() {
/*
========================================
HALT!! RTOS SYSTEM DONT PUT CODE IN HERE
========================================
*/

}

void task_mqtt_rtos(void *data_pass){
  while (1){
    mqtt.loop();
    vTaskDelay(pdMS_TO_TICKS(10)); 
  }
  
}

void task_proccess_rtos(void *data_pass){
  uint16_t value_pass;
  while(1){
    if (xQueueReceive(handler_queue, &value_pass, portMAX_DELAY) == pdPASS){
      Serial.println(value_pass);
    }
    vTaskDelay(pdMS_TO_TICKS(10)); 
  
  }

}

