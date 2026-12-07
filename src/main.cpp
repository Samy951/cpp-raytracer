#include <iostream>
#include <memory>
#include <string>

#include "colour/colour.h"
#include "geometry/plane.h"
#include "geometry/sphere.h"
#include "geometry/triangle.h"
#include "image/image.h"
#include "io/jpeg_saver.h"
#include "light/light.h"
#include "material/lambert_shader.h"
#include "math/vector.h"
#include "render/camera.h"
#include "scene/scene.h"

// A red ball and a blue triangle on a grey floor, saved as a JPEG for the client's preview tool.
// The light plays the sun: far away, up, to the left and behind the eye.
int main() {
    Camera camera(Vector(0, 0, -1), Vector(0, 0, 0), 2);
    Scene scene(Light(Vector(-1000, 1000, -1000), Colour(1, 1, 1)));
    std::shared_ptr<Material> red = std::make_shared<LambertShader>(Colour(1, 0, 0));
    std::shared_ptr<Material> grey = std::make_shared<LambertShader>(Colour(0.8, 0.8, 0.8));
    std::shared_ptr<Material> blue = std::make_shared<LambertShader>(Colour(0.2, 0.4, 1));
    scene.add(std::make_unique<Sphere>(Vector(0, 0, 9), 5, red));
    scene.add(std::make_unique<Plane>(Vector(0, -5, 0), Vector(0, 1, 0), grey));
    // Standing on the floor, in front of the ball's right side.
    scene.add(std::make_unique<Triangle>(Vector(3, -5, 6), Vector(6.8, -5, 6), Vector(4.9, 1, 6), blue));
    Image image = camera.render(scene, 400, 300);
    std::string path = "image.jpg";
    JpegSaver saver;
    saver.save(image, path);
    std::cout << path << "\n";
    return 0;
}
