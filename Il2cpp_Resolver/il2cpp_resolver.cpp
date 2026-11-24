#include "il2cpp_resolver.hpp"
#include <cstdio>
#include <string>
namespace IL2CPP
{

	namespace Dumper2
	{
		// Helper to safely get string
		inline const char *SafeString(const char *str, const char *fallback = "")
		{
			return (str && str[0]) ? str : fallback;
		}
		bool il2cpp_type_is_byref(Unity::il2cppType *type)
		{
			return (type->m_uByref & 1) != 0;
		}
		// Cache for type names to avoid repeated lookups
		static std::unordered_map<uintptr_t, std::string> g_TypeNameCache;

		std::string GetRealTypeName(Unity::il2cppType *type)
		{
			if (!type)
				return "void";

			// Check cache
			uintptr_t typeAddr = reinterpret_cast<uintptr_t>(type);
			auto it = g_TypeNameCache.find(typeAddr);
			if (it != g_TypeNameCache.end())
				return it->second;

			std::string result;

			// Handle byref
			bool isByRef = (type->m_uByref & 1) != 0;

			// Primitive types
			switch (type->m_uType)
			{
			case 0x01:
				result = "void";
				break;
			case 0x02:
				result = "bool";
				break;
			case 0x03:
				result = "char";
				break;
			case 0x04:
				result = "sbyte";
				break;
			case 0x05:
				result = "byte";
				break;
			case 0x06:
				result = "short";
				break;
			case 0x07:
				result = "ushort";
				break;
			case 0x08:
				result = "int";
				break;
			case 0x09:
				result = "uint";
				break;
			case 0x0A:
				result = "long";
				break;
			case 0x0B:
				result = "ulong";
				break;
			case 0x0C:
				result = "float";
				break;
			case 0x0D:
				result = "double";
				break;
			case 0x0E:
				result = "string";
				break;
			case 0x10:
				result = "IntPtr";
				break;
			case 0x11:
				result = "UIntPtr";
				break;

			case 0x12: // CLASS
			case 0x1C: // OBJECT
			{
				// Try il2cpp_class_from_type first
				if (Data.Functions.m_pClassFromType)
				{
					Unity::il2cppClass *klass = reinterpret_cast<Unity::il2cppClass *(IL2CPP_CALLING_CONVENTION)(Unity::il2cppType *)>(Data.Functions.m_pClassFromType)(type);
					if (klass && klass->m_pName)
					{
						if (klass->m_pNamespace && klass->m_pNamespace[0])
							result = std::string(klass->m_pNamespace) + "." + klass->m_pName;
						else
							result = klass->m_pName;

						// Shorten common Unity types
						if (result == "UnityEngine.Vector3")
							result = "Vector3";
						else if (result == "UnityEngine.Vector2")
							result = "Vector2";
						else if (result == "UnityEngine.Quaternion")
							result = "Quaternion";
						else if (result == "UnityEngine.Camera")
							result = "Camera";
						else if (result == "UnityEngine.Transform")
							result = "Transform";
						else if (result == "UnityEngine.GameObject")
							result = "GameObject";
						else if (result == "UnityEngine.Component")
							result = "Component";
						else if (result == "UnityEngine.Ray")
							result = "Ray";
						else if (result == "UnityEngine.Matrix4x4")
							result = "Matrix4x4";
						else if (result == "UnityEngine.Rect")
							result = "Rect";
						break;
					}
				}

				// Fallback to il2cpp_type_get_name
				if (Data.Functions.m_pTypeGetName)
				{
					const char *typeName = reinterpret_cast<const char *(IL2CPP_CALLING_CONVENTION)(Unity::il2cppType *)>(Data.Functions.m_pTypeGetName)(type);
					if (typeName && typeName[0])
					{
						result = typeName;
						// Shorten common types
						if (result == "System.Single")
							result = "float";
						else if (result == "System.Int32")
							result = "int";
						else if (result == "System.Boolean")
							result = "bool";
						else if (result == "System.String")
							result = "string";
						else if (result == "System.Void")
							result = "void";
						else if (result == "System.UIntPtr")
							result = "UIntPtr";
						else if (result == "System.IntPtr")
							result = "IntPtr";
						else if (result.find("UnityEngine.") == 0)
							result = result.substr(11);
						break;
					}
				}
				result = "object";
				break;
			}

			case 0x14:
				result = "array";
				break;
			case 0x15:
				result = "generic";
				break;
			case 0x1D: // SZARRAY
			{
				if (type->m_pArray)
				{
					Unity::il2cppType *elemType = reinterpret_cast<Unity::il2cppType *>(type->m_pArray);
					if (elemType)
						result = GetRealTypeName(elemType) + "[]";
					else
						result = "array";
				}
				else
					result = "array";
				break;
			}
			default:
				result = "object";
				break;
			}

			// Add byref suffix if needed
			if (isByRef && result != "void")
				result = "ref " + result;

			// Cache the result
			g_TypeNameCache[typeAddr] = result;
			return result;
		}

		const char *GetTypeName(Unity::il2cppType *type)
		{
			static std::string cached;
			cached = GetRealTypeName(type);
			return cached.c_str();
		}

		uintptr_t GetModuleBase()
		{
			return reinterpret_cast<uintptr_t>(GetModuleHandleA("Project.dll"));
		}

		uintptr_t GetRVA(void *methodPointer, uintptr_t moduleBase)
		{
			if (!methodPointer || !moduleBase)
				return 0;

			return reinterpret_cast<uintptr_t>(methodPointer) - moduleBase;
		}
		std::string FormatRVA(void *methodPointer)
		{
			static uintptr_t base = GetModuleBase();

			if (!methodPointer)
				return "0x0";

			uintptr_t rva = reinterpret_cast<uintptr_t>(methodPointer) - base;

			char buffer[32];
			snprintf(buffer, sizeof(buffer), "0x%llX", (unsigned long long)rva);
			return std::string(buffer);
		}

		// Get method modifiers as string
		std::string GetMethodModifiers(Unity::il2cppMethodInfo *method)
		{
			if (!method)
				return "";

			std::string modifiers;
			if (method->m_uFlags & 0x0010)
				modifiers += "static ";
			if (method->m_uFlags & 0x0020)
				modifiers += "final ";
			if (method->m_uFlags & 0x0100)
				modifiers += "virtual ";
			if (method->m_uFlags & 0x0200)
				modifiers += "abstract ";
			if (method->m_uFlags & 0x0400)
				modifiers += "override ";

			return modifiers;
		}

		// Get field access level
		const char *GetFieldAccess(Unity::il2cppFieldInfo *field)
		{
			return "public";
		}

		bool DumpClass(FILE *file, Unity::il2cppClass *klass, size_t typeDefIndex, const DumpConfig &config)
		{
			if (!file || !klass || !klass->m_pName)
				return false;

			const char *namespaceName = SafeString(klass->m_pNamespace, "<global>");
			const char *className = SafeString(klass->m_pName);

			fprintf(file, "// Namespace: %s\n", namespaceName);
			fprintf(file, "public class %s", className);

			if (klass->m_pParentClass && klass->m_pParentClass->m_pName &&
				strcmp(klass->m_pParentClass->m_pName, "Object") != 0)
			{
				const char *parentNamespace = SafeString(klass->m_pParentClass->m_pNamespace);
				const char *parentName = SafeString(klass->m_pParentClass->m_pName);
				fprintf(file, " : %s.%s", parentNamespace, parentName);
			}

			fprintf(file, " // TypeDefIndex: %zu\n", typeDefIndex);
			fprintf(file, "{\n");

			// FIELDS SECTION
			if (config.dumpFields)
			{
				std::vector<Unity::il2cppFieldInfo *> fields;
				Class::FetchFields(klass, &fields);

				if (!fields.empty())
				{
					fprintf(file, "\t// Fields\n");
					for (auto field : fields)
					{
						if (!field || !field->m_pName)
							continue;

						std::string fieldType = GetRealTypeName(field->m_pType);
						if (config.includeOffsets)
							fprintf(file, "\tpublic %s %s; // 0x%X\n", fieldType.c_str(), field->m_pName, field->m_iOffset);
						else
							fprintf(file, "\tpublic %s %s;\n", fieldType.c_str(), field->m_pName);
					}
					fprintf(file, "\n");
				}
			}

			// METHODS SECTION
			if (config.dumpMethods)
			{
				std::vector<Unity::il2cppMethodInfo *> methods;
				Class::FetchMethods(klass, &methods);

				if (!methods.empty())
				{
					fprintf(file, "\t// Methods\n");
					for (auto method : methods)
					{
						if (!method || !method->m_pName)
							continue;

						if (strcmp(method->m_pName, ".cctor") == 0)
						{
							fprintf(file, "\t// static constructor\n");
							continue;
						}

						if (strcmp(method->m_pName, ".ctor") == 0)
						{
							fprintf(file, "\tpublic void .ctor() { }\n\n");
							continue;
						}

						std::string returnType = GetRealTypeName(method->m_pReturnType);
						std::string modifiers = GetMethodModifiers(method);

						if (config.includeRVA)
							fprintf(file, "\t// RVA: %s\n", FormatRVA(method->m_pMethodPointer).c_str());

						fprintf(file, "\tpublic %s%s %s(", modifiers.c_str(), returnType.c_str(), method->m_pName);

						// Print parameters
						if (method->m_uArgsCount > 0 && method->m_pParameters)
						{
							for (unsigned char p = 0; p < method->m_uArgsCount; p++)
							{
								if (!method->m_pParameters[p])
									continue;

								std::string paramType = GetRealTypeName(method->m_pParameters[p]);

								const char *paramName = nullptr;
								if (Data.Functions.m_pMethodGetParamName)
								{
									paramName = reinterpret_cast<const char *(IL2CPP_CALLING_CONVENTION)(Unity::il2cppMethodInfo *, unsigned int)>(Data.Functions.m_pMethodGetParamName)(method, p);
								}

								if (!paramName || !paramName[0])
								{
									static char genericName[16];
									snprintf(genericName, sizeof(genericName), "arg%d", p);
									paramName = genericName;
								}

								fprintf(file, "%s %s", paramType.c_str(), paramName);

								if (p < method->m_uArgsCount - 1)
									fprintf(file, ", ");
							}
						}
						fprintf(file, ") { }\n\n");
					}
				}
			}

			fprintf(file, "}\n\n");
			return true;
		}
		// Main dump function (no default args here - declared in header)
		bool DumpIL2CPP(const char *outputPath, const DumpConfig &config)
		{
			FILE *file = fopen(outputPath, "w");
			if (!file)
			{
				printf("ERROR: Failed to create output file: %s\n", outputPath);
				return false;
			}

			void *domain = nullptr;
			try
			{
				domain = IL2CPP::Thread::Attach(IL2CPP::Domain::Get());

				// Write header
				fprintf(file, "// IL2CPP Dump\n");
				fprintf(file, "// Generated: %s\n", __TIMESTAMP__);
				fprintf(file, "// Assembly Count: TBD\n\n");

				size_t assemblyCount = 0;
				Unity::il2cppAssembly **assemblies = IL2CPP::Domain::GetAssemblies(&assemblyCount);

				if (!assemblies || assemblyCount == 0)
				{
					fprintf(file, "// ERROR: No assemblies found\n");
					printf("ERROR: No assemblies found in domain\n");
					fclose(file);
					if (domain)
						IL2CPP::Thread::Detach(domain);
					return false;
				}

				printf("[*] Found %zu assemblies\n", assemblyCount);

				// Process each assembly
				size_t totalClasses = 0;
				for (size_t i = 0; i < assemblyCount; i++)
				{
					Unity::il2cppAssembly *assembly = assemblies[i];
					if (!assembly || !assembly->m_pImage)
						continue;

					Unity::il2cppImage *image = assembly->m_pImage;
					const char *imageName = SafeString(image->m_pNameNoExt, "Unknown");

					fprintf(file, "// ============================================================\n");
					fprintf(file, "// Assembly: %s\n", imageName);
					fprintf(file, "// ============================================================\n\n");

					printf("[*] Processing Assembly: %s\n", imageName);

					size_t classCount = reinterpret_cast<size_t(IL2CPP_CALLING_CONVENTION)(void *)>(IL2CPP::Data.Functions.m_pImageGetClassCount)(image);

					printf("    Classes: %zu\n", classCount);
					totalClasses += classCount;

					for (size_t j = 0; j < classCount; j++)
					{
						Unity::il2cppClass *klass = reinterpret_cast<Unity::il2cppClass *(IL2CPP_CALLING_CONVENTION)(void *, size_t)>(IL2CPP::Data.Functions.m_pImageGetClass)(image, j);

						if (!klass || !klass->m_pName)
							continue;

						if (!DumpClass(file, klass, j, config))
							printf("    WARNING: Failed to dump class at index %zu\n", j);
					}
				}

				printf("[+] Successfully dumped %zu total classes\n", totalClasses);
				fprintf(file, "\n// Total Classes Dumped: %zu\n", totalClasses);
			}
			catch (const std::exception &e)
			{
				printf("ERROR: Exception occurred: %s\n", e.what());
				fprintf(file, "// ERROR: Exception during dump: %s\n", e.what());
				fclose(file);
				if (domain)
					IL2CPP::Thread::Detach(domain);
				return false;
			}

			if (domain)
				IL2CPP::Thread::Detach(domain);
			fclose(file);
			printf("[+] Dump completed successfully: %s\n", outputPath);
			return true;
		}
	}

	bool Initialize(bool m_bWaitForModule)
	{
		if (m_bWaitForModule)
		{
			while (!Data.m_hGameAseembly)
			{
				Data.m_hGameAseembly = GetModuleHandleA(IL2CPP_MAIN_MODULE);
				Sleep(1000); // Prevent high CPU usage!
			}
		}
		else
		{
			Data.m_hGameAseembly = GetModuleHandleA(IL2CPP_MAIN_MODULE);
			if (!Data.m_hGameAseembly)
				return false;
		}

		if (!UnityAPI::Initialize())
			return false;

		return true;
	}

	namespace UnityAPI
	{
		m_eExportObfuscationType m_ExportObfuscation = m_eExportObfuscationType::None;
		int m_iROTObfuscationValue = -1;

		void *ResolveExport(const char *m_pName)
		{
			switch (m_ExportObfuscation)
			{
			case m_eExportObfuscationType::ROT:
			{
				if (m_iROTObfuscationValue == -1) // Bruteforce
				{
					for (int i = 1; 26 > i; ++i)
					{
						void *pReturn = GetProcAddress(Data.m_hGameAseembly, &Unity::Obfuscators::ROT_String(m_pName, i)[0]);
						if (pReturn)
						{
							m_iROTObfuscationValue = i;
							return pReturn;
						}
					}

					return nullptr;
				}

				return GetProcAddress(Data.m_hGameAseembly, &Unity::Obfuscators::ROT_String(m_pName, m_iROTObfuscationValue)[0]);
			}
			default:
				return GetProcAddress(Data.m_hGameAseembly, m_pName);
			}

			return nullptr;
		}

		bool ResolveExport_Boolean(void **m_pAddress, const char *m_pName)
		{
			*m_pAddress = ResolveExport(m_pName);
			IL2CPP_ASSERT(*m_pAddress != nullptr && "Couldn't resolve export!");
			return *m_pAddress != nullptr;
		}

		bool Initialize()
		{
			bool m_bInitExportResolved = false;
			for (int i = 0; m_eExportObfuscationType::MAX > i; ++i)
			{
				m_ExportObfuscation = static_cast<m_eExportObfuscationType>(i);
				if (ResolveExport(IL2CPP_INIT_EXPORT))
				{
					m_bInitExportResolved = true;
					break;
				}
			}

			IL2CPP_ASSERT(m_bInitExportResolved && "Couldn't resolve il2cpp_init!");
			if (!m_bInitExportResolved)
				return false;

			std::unordered_map<const char *, void **> m_uExports =
				{
					{IL2CPP_CLASS_FROM_NAME_EXPORT, &Data.Functions.m_pClassFromName},
					{IL2CPP_CLASS_GET_FIELDS, &Data.Functions.m_pClassGetFields},
					{IL2CPP_CLASS_GET_FIELD_FROM_NAME_EXPORT, &Data.Functions.m_pClassGetFieldFromName},
					{IL2CPP_CLASS_GET_METHODS, &Data.Functions.m_pClassGetMethods},
					{IL2CPP_CLASS_GET_METHOD_FROM_NAME_EXPORT, &Data.Functions.m_pClassGetMethodFromName},
					{IL2CPP_CLASS_GET_PROPERTY_FROM_NAME_EXPORT, &Data.Functions.m_pClassGetPropertyFromName},
					{IL2CPP_CLASS_GET_TYPE_EXPORT, &Data.Functions.m_pClassGetType},
					{IL2CPP_DOMAIN_GET_EXPORT, &Data.Functions.m_pDomainGet},
					{IL2CPP_DOMAIN_GET_ASSEMBLIES_EXPORT, &Data.Functions.m_pDomainGetAssemblies},
					{IL2CPP_FREE_EXPORT, &Data.Functions.m_pFree},
					{IL2CPP_IMAGE_GET_CLASS_EXPORT, &Data.Functions.m_pImageGetClass},
					{IL2CPP_IMAGE_GET_CLASS_COUNT_EXPORT, &Data.Functions.m_pImageGetClassCount},
					{IL2CPP_RESOLVE_FUNC_EXPORT, &Data.Functions.m_pResolveFunction},
					{IL2CPP_STRING_NEW_EXPORT, &Data.Functions.m_pStringNew},
					{IL2CPP_THREAD_ATTACH_EXPORT, &Data.Functions.m_pThreadAttach},
					{IL2CPP_THREAD_DETACH_EXPORT, &Data.Functions.m_pThreadDetach},
					{IL2CPP_TYPE_GET_OBJECT_EXPORT, &Data.Functions.m_pTypeGetObject},
					{IL2CPP_CLASS_FROM_TYPE_EXPORT, &Data.Functions.m_pClassFromType},
					{IL2CPP_TYPE_GET_NAME_EXPORT, &Data.Functions.m_pTypeGetName},
					{IL2CPP_METHOD_GET_PARAM_NAME_EXPORT, &Data.Functions.m_pMethodGetParamName},
				};

			for (std::pair<const char *, void **> m_pExport : m_uExports)
			{
				if (!ResolveExport_Boolean(m_pExport.second, m_pExport.first))
					return false;
			}

			// Unity APIs
			Unity::Camera::Initialize();
			Unity::Component::Initialize();
			Unity::GameObject::Initialize();
			Unity::LayerMask::Initialize();
			Unity::Object::Initialize();
			Unity::RigidBody::Initialize();
			Unity::Transform::Initialize();

			// Caches
			IL2CPP::SystemTypeCache::Initializer::PreCache();

			return true;
		}
	}
}