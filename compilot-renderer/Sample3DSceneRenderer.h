/*

Sample3DSceneRenderer - osirem.com
Copyright OSIREM LTD (C) 2016
bitolyl.com bitcoin-office.com ecn.world

This source is proprietary, and cannot be used, in part or in full without
the express permission of the original author. The original author retain the
rights to use, modify, and/or relicense this code without notice.

*/

#pragma once

#include <dxgi1_4.h>
#include <d3d11_3.h>
#include <d2d1_3.h>
#include <d2d1effects_2.h>
#include <dwrite_3.h>

#include "Common\DeviceResources.h"
#include "Common\StepTimer.h"
#include "ShaderStructures.h"

#include "Include\Cube.h"

extern DirectX::XMMATRIX g_MatrixTP;

namespace ecoin
{
	class vertPosition
		{
		public:
			vertPosition() = default;
			~vertPosition() = default;

			float m_X;
			float m_Y;
			float m_Z;
			float m_R;
			float m_G;
			float m_B;
			float m_A;
			float m_U;
			float m_V;
		};

	class styleFace
		{
		public:
			styleFace() = default;
			~styleFace() = default;

			int m_A;
			int m_B;
			int m_C;
		};

	// This sample renderer instantiates a basic rendering pipeline.
	class Sample3DSceneRenderer : public ecom_base
		{
		public:
			Sample3DSceneRenderer(std::shared_ptr<DX::DeviceResources> deviceResources);
			~Sample3DSceneRenderer();

#if 0
			std::future<void> CreateDeviceDependentResources(void);
#else
			void CreateDeviceDependentResources(void);
#endif
			
			void RestoreTargetedBuffers(void);
			void CreateWindowSizeDependentResources();
			void ReleaseDeviceDependentResources();

			//Styles
			void CreateDeviceDependentStyles(void);
			void ReleaseDeviceDependentStyles(void);

			int acCreateStyle(std::string f_Fragment, std::string f_Pixel);

			void add_StylePosition(int f_Index, float f_X, float f_Y, float f_Z,
								   float f_R, float f_G, float f_B, float f_A,
								   float f_U, float f_V);

			void add_StyleFace(int f_Index, int f_A, int f_B, int f_C);

			void Update(void);

			void Render(int f_Index);
			void Render_Qcom(void);
			void Render_COM(float f_X, float f_Y, time_t f_Trial_Length);
			void Render_Style(int f_Index, float f_X, float f_Y, float f_Z);
			void Render_Curve(void);

			void StartTracking();
			void TrackingUpdate(float positionX);
			void StopTracking();
			bool IsTracking() { return m_tracking; }

			void acGen_GenHesh(void);
			void acSaveCompletePublish_GenHesh_Upper_Reflection(void);

			void acCreateAdmaxDependentResources(void);

			int m_cnt_SCP_Thread;
			int m_cnt_DIV_Thread;

			int m_LowtonTicket;

			std::shared_mutex m_DB_AccessLock;

			int m_IDX;

			int LOWTON_STORAGE;

		private:
			void Rotate(float radians);

			// Cached pointer to device resources.
			std::shared_ptr<DX::DeviceResources> m_deviceResources;

			// Direct3D resources for cube geometry.
			winrt::com_ptr<ID3D11InputLayout>	m_inputLayout;
			winrt::com_ptr<ID3D11InputLayout> m_QCGinputLayout;
			winrt::com_ptr<ID3D11InputLayout>	m_COMinputLayout;
			winrt::com_ptr<ID3D11InputLayout>	m_curveinputLayout;
			std::vector<winrt::com_ptr<ID3D11InputLayout>>	m_vec_StylesLayout;

			winrt::com_ptr<ID3D11Buffer>		m_vertexBuffer;
			winrt::com_ptr<ID3D11Buffer>		m_indexBuffer;
			winrt::com_ptr<ID3D11Buffer>		m_COMvertexBuffer;
			winrt::com_ptr<ID3D11Buffer>		m_COMindexBuffer;
			winrt::com_ptr<ID3D11VertexShader>	m_vertexShader;
			winrt::com_ptr<ID3D11PixelShader>	m_pixelShader;
			winrt::com_ptr<ID3D11Buffer>		m_constantBuffer;
			winrt::com_ptr<ID3D11VertexShader>	m_QCGvertexShader;
			winrt::com_ptr<ID3D11PixelShader>	m_QCGpixelShader;
			winrt::com_ptr<ID3D11Buffer>		m_QCGconstantBuffer;
			winrt::com_ptr<ID3D11VertexShader>	m_COMvertexShader;
			winrt::com_ptr<ID3D11PixelShader>	m_COMpixelShader;
			winrt::com_ptr<ID3D11Buffer>		m_COMconstantBuffer;
			winrt::com_ptr<ID3D11VertexShader>	m_curvevertexShader;
			winrt::com_ptr<ID3D11PixelShader>	m_curvepixelShader;
			winrt::com_ptr<ID3D11Buffer>		m_curveconstantBuffer;

			std::vector<winrt::com_ptr<ID3D11VertexShader>>	m_vec_stylesvertexShader;
			std::vector<winrt::com_ptr<ID3D11PixelShader>>	m_vec_stylespixelShader;
			std::vector<winrt::com_ptr<ID3D11Buffer>>		m_vec_stylesconstantBuffer;
			std::vector<winrt::com_ptr<ID3D11Buffer>>		m_vec_stylesVertexBuffer;
			std::vector<winrt::com_ptr<ID3D11Buffer>>		m_vec_stylesIndicesBuffer;

			// System resources for cube geometry.
			ModelViewProjectionConstantBuffer	m_constantBufferData;
			ModelViewProjectionConstantBuffer	m_QCGconstantBufferData;
			ModelViewProjectionConstantBuffer	m_COMconstantBufferData;
			ModelViewProjectionConstantBuffer	m_curveconstantBufferData;
			std::vector<ModelViewProjectionConstantBuffer> m_vec_stylesconstantBufferData;

			std::vector<std::string> m_vec_StylesShaderFragment;
			std::vector<std::string> m_vec_StylesShaderPixel;

			std::vector<std::vector<std::shared_ptr<vertPosition>>> m_vec_StylesVertPosition;
			std::vector<std::vector<std::shared_ptr<styleFace>>> m_vec_StylesFace;


			std::vector<int> m_vec_indexCount;

			std::vector<int> m_vec_StyleStatus;

			// Variables used with the rendering loop.
			bool	m_loadingComplete;
			bool	m_COMloadingComplete;
			bool	m_curveloadingComplete;
			bool	m_tracking;
			float	m_degreesPerSecond;

			unsigned int	m_indexCount;
		};
}

