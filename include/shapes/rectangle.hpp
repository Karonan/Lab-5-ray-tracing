#ifndef __RECTANGLE_HPP__
#define __RECTANGLE_HPP__

#include <algorithm>
#include <memory>

#include <objects/color.hpp>
#include <objects/hittable.hpp>

#include <materials/base.hpp>

class rectangle : public hittable {
public:
	point3 origin;
	vec3 u;
	vec3 v;
	std::shared_ptr<material> mat;

	rectangle(point3 _origin, vec3 _u, vec3 _v, std::shared_ptr<material> _material) : origin(_origin), u(_u), v(_v), mat(_material) {}

	bool hit(const ray& r, interval ray_interval, hit_record& rec) const override;
};

#endif