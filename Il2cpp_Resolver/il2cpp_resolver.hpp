#pragma once
#include "Includes.hpp"

namespace IL2CPP
{
	/* Must be called once before using any other functions!
	 * Args:
	 * bWaitForModule: (Wait for GameAssembly - can result in infinite loop!)
	 */
	bool Initialize(bool m_bWaitForModule = false);

	namespace UnityAPI
	{
		enum m_eExportObfuscationType
		{
			None = 0,
			ROT = 1,
			MAX = 2,
		};

		extern m_eExportObfuscationType m_ExportObfuscation;

		void *ResolveExport(const char *m_pName);

		bool Initialize();
	}

	namespace Dumper2
	{
		// Configuration structure for dump behavior
		struct DumpConfig
		{
			bool dumpMethods = true;
			bool dumpFields = true;
			bool dumpProperties = true;
			bool deobfuscateNames = false;
			bool includeOffsets = true;
			bool includeRVA = true;
			bool groupByNamespace = true;
		};

		// Main dumping function
		bool DumpIL2CPP(const char *outputPath = "il2cpp_dump.cs",
						const DumpConfig &config = DumpConfig());

		// Utility functions
		const char *GetTypeName(Unity::il2cppType *type);
		std::string GetMethodModifiers(Unity::il2cppMethodInfo *method);
		std::string FormatRVA(void *methodPointer);
	}
}