// Por enquanto é a estrutura meio padrão do projeto. Scripts recilados do Rebonatto
// Não é muito difícil. Basicamente o UUID é a "porta" e as características são os "cômodos" da casa.
// As características essencialmente são propriedades de uma classe. A nossa classe aqui é o serviço.
// Então as características podem representar qualquer coisa: um sensor, um motor, uma bateria...
// Cada característica tem propriedades, que correspondem ao que a gente quer que essa característica realize (ler, escrever, notificar)
// O callback essencialmente é o retorno do cliente para o sistema, pedindo uma ação, como por exemplo "ligue o led pra mim aí"
// Notify notifica o cliente sempre que algo muda (ex: a luz acendou/apagou, a temperatura mudou)
// O Descriptor não viaja junto com os dados. Ele é meio que uma tag pra gente saber o que significa aquele dado, no notify. Exemplo: descriptor: "A temperatura aumentou". O cliente recebe "31". "A temperatura aumentou!"

#include <Arduino.h>
#include <BLEDevice.h>
#include <BLEUtils.h>
#include <BLEServer.h>
#include <BLE2902.h>

#define SERVICE_UUID "4fafc201-1fb5-459e-8fcc-c5c9c331914b"
#define CARACTERISTICA1 "beb5483e-36e1-4688-b7f5-ea07361b26a8" // Essa Lê
#define CARACTERISTICA2 "c5e5483e-36e1-4688-b7f5-ea07361b26a9" // Essa Escreve
#define CARACTERISTICA3 "a3a5483e-36e1-4688-b7f5-ea07361b26a0" // Essa notifica 


valorNotify = 0;
dispositivoConectado = false;

float SensorTemperatura = 30.6;
bool led = true;


class MyServerCallbacks: public BLEServerCallbacks {
    void onConnect(BLEServer* pServer) {
      dispositivoConectado = true;
      Serial.println("Dispositivo Conectado");
    }

    void onDisconnect(BLEServer* pServer) {
      dispositivoConectado = false;
      Serial.println("Conexão desfeita... Voltando a anunciar");
      BLEDevice::startAdvertising(); // Reinicia o anúncio
    }
};

class MyCharacteristicCallbacks: public BLECharacteristicCallbacks {
    void onWrite(BLECharacteristic *pCharacteristic) {
        std::string value = pCharacteristic->getValue();
        String uuid = pCharacteristic->getUUID().toString().c_str();

        Serial.print("Escrita Recebida (Callback) no UUID: ");
        Serial.println(uuid);

        if (value.length() > 0) {
            Serial.print("Valor recebido: ");-
            for (int i = 0; i < value.length(); i++) {
                Serial.print(value[i]);
            }
            Serial.println("\n-----------------");

            // É aqui no callback que a lógica da porra toda funciona pra fazer o led apagar ou acender, por exemplo
        }
    }
};




void setup() {
    Serial.begin(9600);
    Serial.println("Iniciando Servidor BLE...");

    BLEDevice::init("Servidor_BLE_Felipe_Enzo");

    BLEServer *pServer = BLEDevice::createServer();
    pServer->setCallbacks(new MyServerCallbacks());

    BLEService *pService = pServer->createService(SERVICE_UUID);

    CARACTERISTICA1 = pService->createCharacteristic(
                                CARACTERISTICA1,
                                BLECharacteristic::PROPERTY_READ 
                            );
    CARACTERISTICA1->setValue("25.5"); 

    CARACTERISTICA2 = pService->createCharacteristic(
                                CARACTERISTICA2,
                                BLECharacteristic::PROPERTY_WRITE 
                             );
    CARACTERISTICA2->setCallbacks(new MyCharacteristicCallbacks()); 

    CARACTERISTICA3 = pService->createCharacteristic(
                                CARACTERISTICA3,
                                BLECharacteristic::PROPERTY_NOTIFY
                            );
    CARACTERISTICA3->addDescriptor(new BLE2902());

    BLEDescriptor *NotifyDescriptor = new BLEDescriptor(BLEUUID((uint16_t)0x2901));
    NotifyDescriptor->setValue("Valor que notifica");
    CARACTERISTICA3->addDescriptor(NotifyDescriptor);

    pService->start();

    BLEAdvertising *pAdvertising = BLEDevice::getAdvertising();
    pAdvertising->addServiceUUID(SERVICE_A_UUID);
    pAdvertising->setScanResponse(true);
    pAdvertising->setMinPreferred(0x06); 
    pAdvertising->setMinPreferred(0x12);
    BLEDevice::startAdvertising();
    Serial.println("Servidor BLE iniciado e anunciando!");
}

void loop() {
    if (dispositivoConectado) 
    {
        valorNotify++; 
        
        CARACTERISTICA3->setValue((uint8_t*)&valorNotify, 4);
        CARACTERISTICA3->notify();
        
        Serial.print("Notificando valor: ");
        Serial.println(valorNotify);
    }
    
    delay(2000);
}