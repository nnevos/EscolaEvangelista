using UnrealBuildTool;

public class EscolaEvangelistaEditorTarget : TargetRules
{
	public EscolaEvangelistaEditorTarget(TargetInfo Target) : base(Target)
	{
		Type = TargetType.Editor;
		DefaultBuildSettings = BuildSettingsVersion.Latest;
		IncludeOrderVersion = EngineIncludeOrderVersion.Latest;
		ExtraModuleNames.Add("EscolaEvangelista");
	}
}
