#pragma once
#include <glm/glm.hpp>
#include <queue>
typedef glm::vec3 Position;
typedef glm::vec3 Rotation;
typedef glm::vec3 Scale;


#define TRANSFORM_ZERO {.p=glm::vec3(0), .r=glm::vec3(0), .s=glm::vec3(0)}

struct Transform{
    Position p;
    Rotation r;
    Scale s;
};

struct EntityProperties{
    int uid;
    std::string name;
    Transform t;

};

class Entity{
public:
    Entity( Transform, std::str );


    Transform getTransform();

private:
    EntityProperties properties;
};