#include <materials/glass.hpp>

static vec3 reflect(const vec3& v, const vec3& n) {
	return v - n * dot(v, n) * 2;
}

vec3 refract(const vec3& v, const vec3& n, double discriminant, double ratio) {
	return ratio * (v - n * dot(v, n)) - n * sqrt(discriminant);
}

double schlick(double cos_theta, double ref_idx) {
	double r0 = pow((1 - ref_idx) / (1 + ref_idx), 2);
	return r0 + (1 - r0) * pow(1 - cos_theta, 5);
}

bool glass::scatter(const ray& r_in, const hit_record& rec, color& attenuation, ray& scattered) const {
	vec3 out;

	double refraction_ratio = rec.front_face ? (1.0 / ref_idx) : ref_idx;
	vec3 v = unit_vector(r_in.direction());
	vec3 n = rec.normal;
	double cos_theta = fmin(-dot(v, n), 1.0);
	double discriminant = 1 - pow(refraction_ratio, 2) * (1 - pow(cos_theta, 2));

	if (discriminant < 0) {
		out = unit_vector(reflect(v, n));
	}
	else {
		double r = schlick(cos_theta, ref_idx);
		double ran = static_cast <double>(rand()) / static_cast <double>(RAND_MAX);
		if (ran <= r) {
			out = unit_vector(reflect(v, n));
		}
		else {
			out = unit_vector(refract(v, n, discriminant, refraction_ratio));
		}
	}

	scattered = ray(rec.p, out);
	attenuation = color(1.0, 1.0, 1.0);
	return true;
}