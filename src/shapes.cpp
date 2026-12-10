#include "shapes.hpp"

namespace TinyGl {

    void Rectangle::getGeometry(Geometry &geometry) const
    {
        geometry.vertecies.clear();
        geometry.indicies.clear();
        glm::vec2 a ,b,c,d;
        glm::vec3 n_col = color.normalize();
        a = {position};
        b ={position.x+width, position.y};
        c = {position.x + width, position.y + height};
        d = {position.x, position.y+height};
        geometry.vertecies.push_back({a,n_col});
        geometry.vertecies.push_back({b,n_col});
        geometry.vertecies.push_back({c,n_col});
        geometry.vertecies.push_back({d,n_col});

        geometry.indicies.push_back(0);
        geometry.indicies.push_back(1);
        geometry.indicies.push_back(2);
        geometry.indicies.push_back(2);
        geometry.indicies.push_back(3);
        geometry.indicies.push_back(0);

    }

    void Triangle::getGeometry(Geometry &geometry) const
    {
        geometry.vertecies.clear();
        geometry.indicies.clear();
        glm::vec3 n_col = color.normalize();
        geometry.vertecies.push_back({position, n_col});
        geometry.vertecies.push_back({p2, n_col});
        geometry.vertecies.push_back({p3, n_col});

        geometry.indicies.push_back(0);
        geometry.indicies.push_back(1);
        geometry.indicies.push_back(2);
    }

}