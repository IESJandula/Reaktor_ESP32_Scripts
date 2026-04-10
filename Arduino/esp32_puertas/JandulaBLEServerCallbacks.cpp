class JandulaBLEServerCallbacks : public BLEServerCallbacks
{
  void onConnect(BLEServer* pServer) override
  {
    bluetoothClienteConectado = true ;
    Serial.println("INFO: Cliente BLE conectado") ;
  }

  void onDisconnect(BLEServer* pServer) override
  {
    bluetoothClienteConectado = false ;
    Serial.println("INFO: Cliente BLE desconectado") ;

    BLEDevice::startAdvertising() ;
  }

  void iniciarBluetoothBLE()
{
  BLEDevice::init(BLE_NOMBRE_DISPOSITIVO) ;

  servidorBLE = BLEDevice::createServer() ;
  servidorBLE->setCallbacks(new JandulaBLEServerCallbacks()) ;

  BLEService* servicioBLE = servidorBLE->createService(BLE_SERVICE_UUID) ;

  caracteristicaTxBLE = servicioBLE->createCharacteristic
  (
    BLE_CHARACTERISTIC_UUID_TX ,
    BLECharacteristic::PROPERTY_NOTIFY
  ) ;

  caracteristicaTxBLE->addDescriptor(new BLE2902()) ;

  servicioBLE->start() ;

  BLEAdvertising* advertising = BLEDevice::getAdvertising() ;
  advertising->addServiceUUID(BLE_SERVICE_UUID) ;
  advertising->start() ;

  bluetoothInicializado = true ;

  Serial.println("INFO: BLE inicializado correctamente") ;
  Serial.println("INFO: Nombre BLE: " BLE_NOMBRE_DISPOSITIVO) ;
}
} ;