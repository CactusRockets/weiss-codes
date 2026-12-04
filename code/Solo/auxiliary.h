// Impressão dos dados decodificados para debug (incluir depois de model.h)
void debugMessage(const DataFlight &flight)
{
    Serial.println("-------------------------------------");
    Serial.println("Pacote: " + String(flight.getPackage()));
    Serial.println("Altitude: " + String(flight.getAltitude(), 2));
    Serial.println("Aceleração em Z: " + String(flight.getAccelerationZ(), 2));
    Serial.println("Quaternion W: " + String(flight.getQuaternionW(), 2));
    Serial.println("Quaternion X: " + String(flight.getQuaternionX(), 2));
    Serial.println("Quaternion Y: " + String(flight.getQuaternionY(), 2));
    Serial.println("Quaternion Z: " + String(flight.getQuaternionZ(), 2));
    Serial.println("Parachute Value: " + String(flight.getParachute()));
    Serial.println("Drogo Ativado? : " + String(flight.getSkib1() ? "Sim" : "Não"));
    Serial.println("Paraquedas Principal Ativado? : " + String(flight.getSkib2() ? "Sim" : "Não"));
    Serial.println("Latitude: " + String(flight.getLatitude(), 5));
    Serial.println("Longitude: " + String(flight.getLongitude(), 5));
    Serial.println("");
}
