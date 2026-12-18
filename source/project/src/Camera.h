#pragma once
#include <SDL_keyboard.h>
#include <SDL_mouse.h>
#include "Math.h"
#include "Timer.h"

namespace dae
{
	struct Camera final
	{
		Camera() = default;
		Camera(const Vector3& _origin, float _fovAngle) :
			origin{ _origin },
			fovAngle{ _fovAngle }
		{}

		Vector3 origin{};
		float fovAngle{ 90.f };

		Vector3 forward{ 0.266f,-0.453f,0.860f };
		Vector3 up{ Vector3::UnitY };
		Vector3 right{ Vector3::UnitX };

		float totalPitch{ 0.f };
		float totalYaw{ 0.f };

		Matrix cameraToWorld{};

		Matrix CalculateCameraToWorld()
		{
			// Ensure forward is normalized
			Vector3 fwd = forward.Normalized();

			// World up (Y axis)
			Vector3 worldUp = Vector3::UnitY;

			// Calculate right and up vectors
			Vector3 right = Vector3::Cross(worldUp, fwd).Normalized();
			Vector3 up = Vector3::Cross(fwd, right).Normalized();

			// Construct the camera-to-world matrix
			return Matrix(right, up, fwd, origin);
		}

        void Update(Timer* pTimer)
        {
            const float deltaTime = pTimer->GetElapsed();

            constexpr float moveSpeed = 5.0f; // units per second
            constexpr float rotSpeed = 0.25f; // radians per pixel
            constexpr float panSpeed = 0.1f;

            const uint8_t* pKeyboardState = SDL_GetKeyboardState(nullptr);

            Vector3 fwd = forward.Normalized();
            Vector3 right = Vector3::Cross(Vector3::UnitY, fwd).Normalized();
            Vector3 up = Vector3::UnitY;

            // WASD Movement
            if (pKeyboardState[SDL_SCANCODE_W]) origin += fwd * moveSpeed * deltaTime;
            if (pKeyboardState[SDL_SCANCODE_S]) origin -= fwd * moveSpeed * deltaTime;
            if (pKeyboardState[SDL_SCANCODE_A]) origin -= right * moveSpeed * deltaTime;
            if (pKeyboardState[SDL_SCANCODE_D]) origin += right * moveSpeed * deltaTime;

            int mouseX{}, mouseY{};
            const uint32_t mouseState = SDL_GetRelativeMouseState(&mouseX, &mouseY);

            if ((mouseState & SDL_BUTTON(SDL_BUTTON_LEFT)) && (mouseState & SDL_BUTTON(SDL_BUTTON_RIGHT)))
            {
                // Panning: move in view plane (right/up)
                origin += right * float(mouseX) * moveSpeed * deltaTime * panSpeed;
                origin += up * float(-mouseY) * moveSpeed * deltaTime * panSpeed;
            }
            else if (mouseState & SDL_BUTTON(SDL_BUTTON_RIGHT))
            {
                // Rotate Yaw/Pitch
                totalYaw += float(mouseX) * rotSpeed * deltaTime;
                totalPitch -= float(mouseY) * rotSpeed * deltaTime;
            }
            else if (mouseState & SDL_BUTTON(SDL_BUTTON_LEFT))
            {
                // Move Forward/Backward (local) and rotate yaw
                origin += fwd * float(mouseY) * moveSpeed * deltaTime * panSpeed;
                totalYaw += float(mouseX) * rotSpeed * deltaTime;
            }

            // Clamp pitch to avoid flipping
            const float maxPitch = 1.55f; // ~89 degrees in radians
            if (totalPitch > maxPitch) totalPitch = maxPitch;
            if (totalPitch < -maxPitch) totalPitch = -maxPitch;

            // Create rotation matrix from pitch and yaw
            Matrix finalRotation = Matrix::CreateRotation(totalPitch, totalYaw, 0.0f);

            // Update forward vector (default is Z+)
            forward = finalRotation.TransformVector(Vector3::UnitZ);
            forward.Normalize();
        }
	};
}
