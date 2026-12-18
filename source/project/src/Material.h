#pragma once
#include "Math.h"
#include "DataTypes.h"
#include "BRDFs.h"

namespace dae
{
#pragma region Material BASE
	class Material
	{
	public:
		Material() = default;
		virtual ~Material() = default;

		Material(const Material&) = delete;
		Material(Material&&) noexcept = delete;
		Material& operator=(const Material&) = delete;
		Material& operator=(Material&&) noexcept = delete;

		/**
		 * \brief Function used to calculate the correct color for the specific material and its parameters
		 * \param hitRecord current hitrecord
		 * \param l light direction
		 * \param v view direction
		 * \return color
		 */
		virtual ColorRGB Shade(const HitRecord& hitRecord = {}, const Vector3& l = {}, const Vector3& v = {}) = 0;
	};
#pragma endregion

#pragma region Material SOLID COLOR
	//SOLID COLOR
	//===========
	class Material_SolidColor final : public Material
	{
	public:
		Material_SolidColor(const ColorRGB& color) : m_Color(color) {}

		ColorRGB Shade(const HitRecord& hitRecord, const Vector3& l, const Vector3& v) override
		{
			return m_Color;
		}

	private:
		ColorRGB m_Color{ colors::White };
	};
#pragma endregion

#pragma region Material LAMBERT
	//LAMBERT
	//=======
	class Material_Lambert final : public Material
	{
	public:
		Material_Lambert(const ColorRGB& diffuseColor, float diffuseReflectance) :
			m_DiffuseColor(diffuseColor), m_DiffuseReflectance(diffuseReflectance) {}

		ColorRGB Shade(const HitRecord& hitRecord = {}, const Vector3& l = {}, const Vector3& v = {}) override
		{
			return BRDF::Lambert(m_DiffuseReflectance, m_DiffuseColor);
		}

	private:
		ColorRGB m_DiffuseColor{ colors::White };
		float m_DiffuseReflectance{ 1.f }; //kd
	};
#pragma endregion

#pragma region Material LAMBERT PHONG
	//LAMBERT-PHONG
	//=============
	class Material_LambertPhong final : public Material
	{
	public:
		Material_LambertPhong(const ColorRGB& diffuseColor, float kd, float ks, float phongExponent) :
			m_DiffuseColor(diffuseColor), m_DiffuseReflectance(kd), m_SpecularReflectance(ks),
			m_PhongExponent(phongExponent) {}

		ColorRGB Shade(const HitRecord& hitRecord = {}, const Vector3& l = {}, const Vector3& v = {}) override
		{
			// Diffuse
			ColorRGB diffuse = BRDF::Lambert(m_DiffuseReflectance, m_DiffuseColor);

			// Specular (Phong)
			ColorRGB specular = BRDF::Phong(m_SpecularReflectance, m_PhongExponent, l, v, hitRecord.normal);

			return diffuse + specular;
		}

	private:
		ColorRGB m_DiffuseColor{ colors::White };
		float m_DiffuseReflectance{ 0.5f }; //kd
		float m_SpecularReflectance{ 0.5f }; //ks
		float m_PhongExponent{ 1.f }; //Phong Exponent
	};
#pragma endregion

#pragma region Material COOK TORRENCE
	//COOK TORRENCE
	class Material_CookTorrence final : public Material
	{
	public:
		Material_CookTorrence(const ColorRGB& albedo, float metalness, float roughness) :
			m_Albedo(albedo), m_Metalness(metalness), m_Roughness(roughness) {}

		ColorRGB Shade(const HitRecord& hitRecord = {}, const Vector3& l = {}, const Vector3& v = {}) override
		{
			// Cook-Torrance BRDF
			const Vector3& N = hitRecord.normal;
			const Vector3& L = l.Normalized();
			const Vector3& V = v.Normalized();
			Vector3 H = (V + L).Normalized();

			float NdotL = std::max(Vector3::Dot(N, L), 0.0f);
			float NdotV = std::max(Vector3::Dot(N, V), 0.0f);
			float NdotH = std::max(Vector3::Dot(N, H), 0.0f);
			float VdotH = std::max(Vector3::Dot(V, H), 0.0f);

			// Fresnel
			ColorRGB F0 = ColorRGB{ 0.04f, 0.04f, 0.04f };
			F0 = ColorRGB::Lerp(F0, m_Albedo, m_Metalness);
			ColorRGB F = BRDF::FresnelFunction_Schlick(H, V, F0);

			// Distribution
			float D = BRDF::NormalDistribution_GGX(N, H, m_Roughness);

			// Geometry
			float G = BRDF::GeometryFunction_Smith(N, V, L, m_Roughness);

			// Specular
			ColorRGB numerator = F * D * G;
			float denominator = 4.0f * NdotV * NdotL + 0.001f;
			ColorRGB specular = numerator / denominator;

			// Diffuse (only for non-metals)
			ColorRGB kd = ColorRGB{ 1,1,1 } - F;
			kd = kd * (1.0f - m_Metalness);
			ColorRGB diffuse = m_Albedo / M_PI;

			// Final color
			return (kd * diffuse + specular) * NdotL;
		}

	private:
		ColorRGB m_Albedo{ 0.955f, 0.637f, 0.538f }; //Copper
		float m_Metalness{ 1.0f };
		float m_Roughness{ 0.1f }; // [1.0 > 0.0] >> [ROUGH > SMOOTH]
	};
#pragma endregion
}
