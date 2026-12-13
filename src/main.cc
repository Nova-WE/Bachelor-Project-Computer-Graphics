#include "rtweekend.h"
#include "camera.h"
#include "triangleModel.h"
#include "testing/testing.h"
#include <cstdlib>
#include <cstring>
#include <iostream>

#define BLACK glm::vec4(0, 0, 0, 1)
#define SKY glm::vec4(0.5, 0.7, 1.0, 1)

void generateHeatmap(const char* modelPath, camera cam) {
    const auto model = make_shared<triangleModel>(modelPath);
    const Heatmap h(modelPath);

    constexpr float lowerLimit = 1;
    constexpr float upperLimit = 3000;

    h.generate(*model, cam, lowerLimit, upperLimit);
}

static void renderCornellBox(camera cam) {
    cam.imageWidth = 1000;
    cam.aspectRatio = 1.0;
    cam.vFov = 40.0f;
    cam.backgroundColor = BLACK;

    constexpr auto modelPath = "../models/CornellBoxSphere.obj";
    const auto model = make_shared<triangleModel>(modelPath);
    const Rendering r(modelPath);
    r.fastRender(modelPath, *model, cam, "/medium_NEE.png");
}

static void renderCornellSpheres(camera cam) {
    cam.imageWidth = 1000;
    cam.aspectRatio = 1000.0 / 780.0;
    cam.vFov = 31.0f;
    cam.backgroundColor = BLACK;

    constexpr auto modelPath = "../models/CornellBoxShinySpheres.obj";
    const auto model = make_shared<triangleModel>(modelPath);
    const Rendering r(modelPath);
    r.fastRender(modelPath, *model, cam, "/Disney.png");
}

static void renderDragonGI(camera cam) {
    cam.imageWidth = 1000;
    cam.aspectRatio = 16.0 / 9.0;
    cam.vFov = 23.0f;
    cam.backgroundColor = SKY;

    constexpr auto modelPath = "../models/dragonGI.obj";
    const auto model = make_shared<triangleModel>(modelPath);
    const Rendering r(modelPath);
    r.fastRender(modelPath, *model, cam, "/Disney.png");
}

static void runDepthTest(camera cam) {
    cam.imageWidth = 1000;
    cam.aspectRatio = 1.0;
    cam.vFov = 40.0f;
    cam.backgroundColor = BLACK;

    constexpr auto modelPath = "../models/CornellBoxSphere.obj";
    const auto model = make_shared<triangleModel>(modelPath);
    const Rendering r(modelPath);

    r.depthTest(*model, cam);
}

static void renderSpozna(camera cam) {
    cam.imageWidth = 1000;
    cam.aspectRatio = 16.0 / 9.0;
    cam.vFov = 45.0f;
    cam.backgroundColor = SKY;

    constexpr auto modelPath = "../models/spozna/spozna.obj";
    const auto model = make_shared<triangleModel>(modelPath);
    const Rendering r(modelPath);
    r.fastRender(modelPath, *model, cam, "/Disney2.png");
}

static void renderVeachMISTest(camera cam) {
    cam.imageWidth = 1000;
    cam.aspectRatio = 1.0;
    cam.vFov = 40.0f;
    cam.backgroundColor = BLACK;

    constexpr auto modelPath = "../models/VeachReflectionTest.obj";
    const auto model = make_shared<triangleModel>(modelPath);
    const Rendering r(modelPath);
    r.fastRender(modelPath, *model, cam, "/Disney.png");
}

static void renderLivingRoom(camera cam) {
    cam.imageWidth = 1000;
    cam.aspectRatio = 16.0 / 9.0;
    cam.vFov = 40.0f;
    cam.backgroundColor = SKY;

    constexpr auto modelPath = "../models/livingRoom/livingRoom.obj";
    const auto model = make_shared<triangleModel>(modelPath);
    const Rendering r(modelPath);
    r.fastRender(modelPath, *model, cam, "/Disney.png");
}

static void renderMaterialTest(camera cam) {
    cam.imageWidth = 1000;
    cam.aspectRatio = 3.0 / 1.0;
    cam.vFov = 14.0f;
    cam.backgroundColor = color(0.1, 0.1, 0.1, 1.0);

    constexpr auto modelPath = "../models/MaterialTest.obj";
    const auto model = make_shared<triangleModel>(modelPath);
    const Rendering r(modelPath);
    r.fastRender(modelPath, *model, cam, "/Disney.png");
}


int main(const int argc, char **argv) {
    if (argc > 1) {
        if (std::strcmp(argv[1], "--seed") == 0 && argc > 2) {
            char *end = nullptr;
            const auto seed = std::strtoull(argv[2], &end, 10);
            if (end == argv[2] || *end != '\0') {
                std::cerr << "Invalid seed: " << argv[2] << "\n";
                return 1;
            }
            setRandomSeed(seed);
        } else {
            std::cerr << "Usage: " << argv[0] << " [--seed UINT64]\n";
            return 1;
        }
    }

    //setRandomSeed(123456789); // Default seed for reproducibility

    // set view axis to -Y on export in Blender !!!!
    camera cam;
    cam.maxDepth = 2;
    cam.samplesPerPixel = 40;
    cam.brdfSamples = 1;
    cam.lightSamples = 1;

    // Feature Toggles
    cam.nextEventEstimation = true;
    cam.russianRoulette = true;
    cam.powerHeuristic = 1.0f;
    cam.fixedProbability = false;

    renderCornellBox(cam);

    //runDepthTest(cam);

    //r.sampleTest(*model, cam);

    //Rendering::bucketTest(*model, cam);

    //generateHeatmap(modelPath, cam);

    //averageTriangleIntersections::calculate(*model, cam);

    /*
    renderModel("../models/occlusionCubesLow.obj", cam);
    renderModel("../models/occlusionCubesMiddle.obj", cam);
    renderModel("../models/occlusionCubesHigh.obj", cam);
    */
}
