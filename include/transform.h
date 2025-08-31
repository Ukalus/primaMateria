
#include <glm/glm.hpp>


class Transform {
    public:
    Transform(): position(0.0f), rotation(0.0f), scale(1.0f) {}
    Transform(const glm::vec3& position, const glm::vec3& rotation, const glm::vec3& scale);
    glm::vec3 position;
    glm::vec3 rotation;
    glm::vec3 scale;
};