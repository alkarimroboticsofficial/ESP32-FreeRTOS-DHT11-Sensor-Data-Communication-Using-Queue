#include <Arduino.h>
#include <DHT.h>

#define DHTPIN 14
#define DHTTYPE DHT11

DHT dht(DHTPIN, DHTTYPE);

struct sensordata{
    float temperature;
    float humidity;
};

TaskHandle_t readinghandle;
TaskHandle_t writtinghandle;
QueueHandle_t myqueue;
void reading(void *parameter)
{
    sensordata sender;
    while(1)
    {
        sender.temperature = dht.readTemperature();
        sender.humidity = dht.readHumidity();
        
    if (isnan(temperature) || isnan(humidity))
    {
        Serial.println("Failed to read DHT11!");
        vTaskDelay(2000);
        return;
    }
        xQueueSend(myqueue,&sender,portMAX_DELAY);
        vTaskDelay(1000);

    }
}
void wirtting( void *parameter){
    sensordata recever;
    while(1){
    xQueueRecevie(myqueue,&recever,portMAX_DELAY);
     Serial.print("Temperature: ");
     Serial.print(recever.temperature);
     Serial.println(" °C");

    Serial.print("Humidity: ");
    Serial.print(recever.humidity);
    Serial.println(" %");
     vTaskDelay(1000);
    }

}

void setup()
{
    Serial.begin(115200);
    dht.begin();
    Serial.println("DHT11 Started");
    myqueue =xQueueCreate(5,sizeof(sensordata));
    xTaskCreate(reading,"reading",2000,NULL,1,&readinghandle);
    xTaskCreate(Writting,"writtting",2000,NULL,1,&writtinghandle);
}

void loop()
{

}
