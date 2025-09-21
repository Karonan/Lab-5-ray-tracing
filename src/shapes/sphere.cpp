#include <cmath>

#include <shapes/sphere.hpp>

#include <objects/color.hpp>
#include <objects/interval.hpp>
#include <objects/hit_record.hpp>
#include <objects/vec3.hpp>

bool sphere::hit(const ray& r, interval ray_interval, hit_record& rec) const {
	point3 oc = r.origin() - center;
	double a = dot(r.direction(), r.direction());
	double b = 2 * dot(oc, r.direction());
	double c = dot(oc, oc) - radius * radius;
	double discriminant = b * b - 4 * a * c;
	if (discriminant >= 0) {
		double t1 = (-b - sqrt(discriminant)) / (2.0 * a);
		double t2 = (-b + sqrt(discriminant)) / (2.0 * a);
		double t = (t1 < t2) ? t1 : t2;
		if (t1 < ray_interval.min || t1 > ray_interval.max) {
			if (t2 < ray_interval.min || t2 > ray_interval.max) {
				return false;
			}
			t = t2;
		}
		rec.t = t;
		rec.p = r.at(t);
		vec3 outward_normal = (rec.p - center) / radius;
		rec.set_face_normal(r, outward_normal);
		rec.mat = this->mat;
		return true;
	}
	return false;
}