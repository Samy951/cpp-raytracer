#include <iostream>
#include <memory>
#include <string>

#include "colour/colour.h"
#include "geometry/plane.h"
#include "geometry/sphere.h"
#include "image/image.h"
#include "io/png_saver.h"
#include "light/light.h"
#include "material/lambert_shader.h"
#include "math/vector.h"
#include "render/camera.h"
#include "scene/scene.h"

// A red ball on a grey floor. The light plays the sun: far away, up, to the left and behind the eye.
int main() {
    Camera camera(Vector(0, 0, -1), Vector(0, 0, 0), 2);
    Scene scene(Light(Vector(-1000, 1000, -1000), Colour(1, 1, 1)));
    std::shared_ptr<Material> red = std::make_shared<LambertShader>(Colour(1, 0, 0));
    std::shared_ptr<Material> grey = std::make_shared<LambertShader>(Colour(0.8, 0.8, 0.8));
    scene.add(std::make_unique<Sphere>(Vector(0, 0, 9), 5, red));
    scene.add(std::make_unique<Plane>(Vector(0, -5, 0), Vector(0, 1, 0), grey));
    Image image = camera.render(scene, 400, 300);
    std::string path = "image.png";
    PngSaver saver;
    saver.save(image, path);
    std::cout << path << "\n";
    return 0;
}
