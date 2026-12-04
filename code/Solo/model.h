#include <ArduinoJson.h>

float maxVelocity = 0;
float maxAcceleration = 0;
float maxAltitude = 0;

class DataFlight
{
private:
    int package;
    float altitude;
    float accelerationZ;
    float quaternionW;
    float quaternionX;
    float quaternionY;
    float quaternionZ;
    int parachute;
    bool skib1;
    bool skib2;
    double latitude;
    double longitude;
    float velocity;
    float velocityX;
    float velocityY;
    float velocityZ;
    float acceleration;
    float accelerationX;
    float accelerationY;
    // float maximumAltitude;
    // float maximumVelocity;
    // float maximumAcceleration;

public:
    // Construtor padrão
    DataFlight()
        : package(0), altitude(0.0), accelerationZ(0.0), quaternionW(1.0), 
          quaternionX(0.0), quaternionY(0.0), quaternionZ(0.0), parachute(0),
          skib1(false), skib2(false), latitude(0.0), longitude(0.0), velocity(0.0), velocityX(0.0),
          velocityY(0.0), velocityZ(0.0), acceleration(0.0), accelerationX(0.0), 
          accelerationY(0.0) {}

    // Preenche os dados a partir do JSON enviado pela aviônica:
    // {"n":pacote,"a":altitude,"z":accelZ,"q":[w,x,y,z],"p":paraquedas,"g":[lat,long]}
    // Retorna false, sem alterar o objeto, se a mensagem estiver incompleta ou corrompida
    bool fromJson(const String &message)
    {
        StaticJsonDocument<512> doc;
        DeserializationError error = deserializeJson(doc, message);
        if (error)
        {
            Serial.print("JSON inválido: ");
            Serial.println(error.c_str());
            return false;
        }

        JsonArray q = doc["q"];
        JsonArray g = doc["g"];

        if (!doc["n"].is<int>() || !doc["a"].is<float>() || !doc["z"].is<float>() ||
            !doc["p"].is<int>() || q.size() != 4 || g.size() != 2)
        {
            Serial.println("JSON com campos faltando");
            return false;
        }

        package = doc["n"];
        altitude = doc["a"];
        accelerationZ = doc["z"];
        quaternionW = q[0];
        quaternionX = q[1];
        quaternionY = q[2];
        quaternionZ = q[3];
        parachute = doc["p"];
        skib1 = (parachute > 0);
        skib2 = (parachute > 1);
        latitude = g[0];
        longitude = g[1];

        // Valores default que precisam mudar no futuro
        velocity = 1;
        velocityX = 5;
        velocityY = 10;
        velocityZ = 10;
        acceleration = 1;
        accelerationX = 1;
        accelerationY = 5;

        return true;
    }

    // Getters
    int getPackage() const { return package; }
    float getAltitude() const { return altitude; }
    float getAccelerationZ() const { return accelerationZ; }
    float getQuaternionW() const { return quaternionW; }
    float getQuaternionX() const { return quaternionX; }
    float getQuaternionY() const { return quaternionY; }
    float getQuaternionZ() const { return quaternionZ; }
    int getParachute() const { return parachute; }
    bool getSkib1() const { return skib1; }
    bool getSkib2() const { return skib2; }
    double getLatitude() const { return latitude; }
    double getLongitude() const { return longitude; }
    float getVelocity() const { return velocity; }
    float getVelocityX() const { return velocityX; }
    float getVelocityY() const { return velocityY; }
    float getVelocityZ() const { return velocityZ; }
    float getAcceleration() const { return acceleration; }
    float getAccelerationX() const { return accelerationX; }
    float getAccelerationY() const { return accelerationY; }
    float getMaximumAltitude() { 
      if (altitude > maxAltitude) {
        maxAltitude = altitude;
      }
      return maxAltitude; 
    }
    float getMaximumAcceleration() { 
      if (acceleration > maxAcceleration){ 
        maxAcceleration = acceleration;
      }
      return maxAcceleration; 
    }
    float getMaximumVelocity() { 
      if (velocity > maxVelocity) {
        maxVelocity = velocity;
      }
      return maxVelocity; 
    }

    // Setters
    void setPackage(int pkg) { package = pkg; }
    void setAltitude(float alt) { altitude = alt; }
    void setAccelerationZ(float accZ) { accelerationZ = accZ; }
    void setQuaternionW(float quatW) { quaternionW = quatW; }
    void setQuaternionX(float quatX) { quaternionX = quatX; }
    void setQuaternionY(float quatY) { quaternionY = quatY; }
    void setQuaternionZ(float quatZ) { quaternionZ = quatZ; }
    void setParachute(int par) { parachute = par; }
    void setLatitude(double lat) { latitude = lat; }
    void setLongitude(double lon) { longitude = lon; }
    void setVelocity(float vel) { velocity = vel; }
    void setVelocityX(float velX) { velocityX = velX; }
    void setVelocityY(float velY) { velocityY = velY; }
    void setVelocityZ(float velZ) { velocityZ = velZ; }
    void setAcceleration(float acc) { acceleration = acc; }
    void setAccelerationX(float accX) { accelerationX = accX; }
    void setAccelerationY(float accY) { accelerationY = accY; }
    void setMaximumVelocity(float vel) { 
      if (vel > maxVelocity) {
        maxVelocity = vel;
      }
    }
    void setMaximumAcceleration(float acc) { 
      if (acc > maxAcceleration) {
        maxAcceleration = acc;
      }
    }
    void setMaximumAltitude(float alt) { 
      if (alt > maxAltitude) {
        maxAltitude = alt;
      } 
    }
};
