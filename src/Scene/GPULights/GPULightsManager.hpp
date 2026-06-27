#pragma once

#include <vector>
#include <GL/glew.h>
#include <glm/glm.hpp>
#include <glm/gtc/type_ptr.hpp>
#include "GPULight.hpp"
#include "GPUPointLight.hpp"


class GPULightsManager  {
    private:
        static constexpr int MAX_LIGHTS_GPU = 8;
        // Vector de llums contingudes la mon
        vector<shared_ptr<GPUPointLight>> lights;
        // Llum ambient global:
        vec3  ambientLight;

        vector<int> shaderIndices;

    public:
        GPULightsManager()  {
            ambientLight = vec3(0.2f, 0.2f, 0.2f);
        }
        
        void setAmbientLight(vec3 a) {
            ambientLight = a;
        }

        void toGPU(GLuint program) {
            if (program == 0) return;

            ambientLightToGPU(program, ambientLight);

            for (size_t i = 0; i < lights.size(); ++i) {
                if (lights[i]) {
                    lights[i]->toGPU(program);
                    lights[i]->updateToGPU(static_cast<int>(i));
                }
            }

            GLint locLights = glGetUniformLocation(program, "numLights");
            if (locLights != -1) {
                glUniform1i(locLights, static_cast<int>(lights.size()));
            }
        }
        

        void addLight(shared_ptr<GPUPointLight> l) {
            lights.push_back(l);
        }

        void clear() {
            lights.clear();
        }

        void ambientLightToGPU(GLuint program, vec3 a) {
            if (program == 0) return;

            ambientLight = a;
            auto ambientLightLoc = glGetUniformLocation(program, "ambientLight");

            if (ambientLightLoc != -1) glUniform3fv(ambientLightLoc, 1, glm::value_ptr(ambientLight));
        }

        void updateAllLights(GLuint program, vector<GPUPointLight> &lightsNew) {
            if (program == 0) return;
            
            lights.clear();

            for (size_t i = 0; i < lightsNew.size(); i++) {
                lights.push_back(make_shared<GPUPointLight>(
                    lightsNew[i].getPos(),
                    lightsNew[i].getIa(),
                    lightsNew[i].getId(),
                    lightsNew[i].getIs(),
                    lightsNew[i].getA(),
                    lightsNew[i].getB(),
                    lightsNew[i].getC(),
                    lightsNew[i].isEnabled()));
            }

            toGPU(program);
        }

        void updateSingleLight(GLuint program, GPUPointLight &pl, int index) {
            if (program == 0) return;
            if (index < 0 || static_cast<size_t>(index) >= lights.size()) return;

            lights[index] = make_shared<GPUPointLight>(pl.getPos(), pl.getIa(), pl.getId(), pl.getIs(),
                                                        pl.getA(), pl.getB(), pl.getC(), pl.isEnabled());
            
            lights[index]->toGPU(program);
            lights[index]->updateToGPU(index);
        }


};