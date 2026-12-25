#include "llvm/Pass.h"
#include "llvm/IR/Module.h"
#include "llvm/Passes/PassBuilder.h"
#include "llvm/Plugins/PassPlugin.h"
#include "llvm/Support/raw_ostream.h"

using namespace llvm;

namespace {

class SkeletonPass : public PassInfoMixin<SkeletonPass>
{
public:
	PreservedAnalyses run(Module &M, ModuleAnalysisManager &AM)
	{
		for (Function &F : M) {
			for (BasicBlock &BB : F) {
				for (Instruction &I : BB) {
					errs() << I << "\n";
				}
			}
		}
		return PreservedAnalyses::all();
	};

private:
};

}

extern "C" LLVM_ATTRIBUTE_WEAK ::llvm::PassPluginLibraryInfo
llvmGetPassPluginInfo()
{
	return {
		.APIVersion = LLVM_PLUGIN_API_VERSION,
		.PluginName = "Skeleton pass",
		.PluginVersion = "v0.1",
		.RegisterPassBuilderCallbacks = [](PassBuilder &PB) {
			PB.registerPipelineStartEPCallback(
				[](ModulePassManager &MPM, OptimizationLevel Level) {
					MPM.addPass(SkeletonPass());
				});
		}
	};
}

/* vim:set sw=8: */
