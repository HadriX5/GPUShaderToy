#pragma once

#include "GPUObject.hpp"
#include "GPUMesh.hpp"
#include "GPUCub.hpp"
#include <memory>

class GPUObjectFactory
{
    GPUObjectFactory(){};

public:
    typedef enum  {
        BOX,
        MESH
    } OBJECT_TYPES;

    static GPUObjectFactory& getInstance() {
        static GPUObjectFactory instance;
        return instance;
    }

    shared_ptr<GPUObject> createObject(OBJECT_TYPES t);
    OBJECT_TYPES getIndexType (shared_ptr<GPUObject> l);

};