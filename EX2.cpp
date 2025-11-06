#include <iostream>
#include <vector>
#include <memory>
#include <cmath>
using namespace std;

struct Vec3 {
    float x, y, z;

    Vec3(float a=0, float b=0, float c=0) : x(a), y(b), z(c) {}

    Vec3 operator-(const Vec3& other) const {
        return Vec3(x - other.x, y - other.y, z - other.z);
    }

    float longueur() const {
        return sqrt(x*x + y*y + z*z);
    }

    Vec3 normaliser() const {
        float l = longueur();
        return l != 0 ? Vec3(x/l, y/l, z/l) : Vec3(0,0,0);
    }

    float dot(const Vec3& other) const {
        return x*other.x + y*other.y + z*other.z;
    }
};

class Lumiere {
public:
    virtual float intensite(const Vec3& position) const = 0;
    virtual ~Lumiere() = default;
};

class LumiereDirectionnelle : public Lumiere {
private:
    Vec3 direction;
    float couleur; 
public:
    LumiereDirectionnelle(const Vec3& dir, float c) 
        : direction(dir.normaliser()), couleur(c) {}

    float intensite(const Vec3& position) const override {
        return couleur;
    }
};


class LumierePonctuelle : public Lumiere {
private:
    Vec3 positionLumiere;
    float attenuation;
    float couleur;
public:
    LumierePonctuelle(const Vec3& pos, float att, float c)
        : positionLumiere(pos), attenuation(att), couleur(c) {}

    float intensite(const Vec3& position) const override {
        float dist = (position - positionLumiere).longueur();
        return couleur / (1 + attenuation * dist * dist);
    }
};


class LumiereSpot : public Lumiere {
private:
    Vec3 positionLumiere;
    Vec3 direction;
    float angle; 
    float couleur;
public:
    LumiereSpot(const Vec3& pos, const Vec3& dir, float ang, float c)
        : positionLumiere(pos), direction(dir.normaliser()), angle(ang), couleur(c) {}

    float intensite(const Vec3& position) const override {
        Vec3 toPoint = (position - positionLumiere).normaliser();
        float cosAngle = direction.dot(toPoint);
        if (cosAngle > cos(angle)) {
            float dist = (position - positionLumiere).longueur();
            return couleur * cosAngle / (1 + dist);
        }
        return 0.0f;
    }
};


float calculerEclairage(const Vec3& point, const vector<unique_ptr<Lumiere>>& lumieres) {
    float total = 0.0f;
    for (const auto& l : lumieres) {
        total += l->intensite(point);
    }
    return total;
}


int main() {
    vector<unique_ptr<Lumiere>> lumieres;

    
    lumieres.push_back(make_unique<LumiereDirectionnelle>(Vec3(1, -1, 0), 1.0f));
    lumieres.push_back(make_unique<LumierePonctuelle>(Vec3(2, 2, 0), 0.1f, 2.0f));
    lumieres.push_back(make_unique<LumiereSpot>(Vec3(0, 0, 0), Vec3(1, 1, 0), 3.1415/6, 3.0f));


    vector<Vec3> points = { Vec3(1,0,0), Vec3(0,1,0), Vec3(3,3,0) };

    for (const auto& p : points) {
        cout << "Éclairage en (" << p.x << "," << p.y << "," << p.z << ") = "
             << calculerEclairage(p, lumieres) << endl;
    }

    return 0;
}
