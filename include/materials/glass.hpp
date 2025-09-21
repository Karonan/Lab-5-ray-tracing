#ifndef __GLASS_HPP__
#define __GLASS_HPP__

#include <materials/base.hpp>

class glass : public material {
public:
	double ref_idx;

	glass(double ref_idx) : ref_idx(ref_idx) {}

	bool scatter(const ray& r_in, const hit_record& rec, color& attenuation, ray& scattered) const override;
};

#endif