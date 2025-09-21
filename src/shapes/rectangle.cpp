#include <cmath>

#include <shapes/rectangle.hpp>

#include <objects/color.hpp>
#include <objects/interval.hpp>
#include <objects/hit_record.hpp>
#include <objects/vec3.hpp>

bool rectangle::hit(const ray& r, interval ray_interval, hit_record& rec) const {
	vec3 n = unit_vector(cross(u, v));
	double denominator = dot(r.direction(), n);
	if (fabs(denominator) < 1e-8) {
		return false;
	}
	double hit_distance = dot(origin - r.origin(), n) / denominator;
	if (hit_distance < 0) {
		return false;
	}
	else {
		vec3 w = r.origin() + hit_distance * r.direction() - origin;

		// solving 2x2 linear system
		double a = dot(u, u);
		double b = dot(v, u);
		double c = dot(v, v);
		double d = dot(w, u);
		double e = dot(w, v);

		// 2 equations
		// d = s*a + t*b
		// e = s*b + t*c
		double det = a * c - b * b;
		if (fabs(det) < 1e-8) {
			return false;
		}
		double s = (c * d - b * e) / det;
		double t = (a * e - b * d) / det;

		if (s >= 0 && s <= 1 && t >= 0 && t <= 1) {
			rec.t = hit_distance;
			rec.p = r.at(hit_distance);
			rec.set_face_normal(r, n);
			rec.mat = this->mat;
			return true;
		}
		else {
			return false;
		}
	}
}