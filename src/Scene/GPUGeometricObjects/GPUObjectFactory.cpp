#include "GPUObjectFactory.hpp"


// Trobaràs l'enumeració d'OBJECT_TYPES en el fitxer FactoryObject.hh
shared_ptr<GPUObject> GPUObjectFactory::createObject(OBJECT_TYPES t)
{
    shared_ptr<GPUObject> o;
    switch (t) {
    case MESH:
        o = make_shared<GPUMesh>();
        break;
    case BOX:
        o = make_shared<GPUCub>();
        break;
    
    default:
        break;
    }

    return o;
}

GPUObjectFactory::OBJECT_TYPES GPUObjectFactory::getIndexType(shared_ptr<GPUObject> l) {
    if (dynamic_pointer_cast<GPUMesh>(l) != nullptr) {
        return OBJECT_TYPES::MESH;

    } else if (dynamic_pointer_cast<GPUCub>(l) != nullptr) {
        return OBJECT_TYPES::BOX;
    }
    return OBJECT_TYPES::MESH;
}


