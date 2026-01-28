#include <stdio.h>
#include <stdint.h>
#include <wasmedge/wasmedge.h>

int main() {
WasmEdge_Result res;
WasmEdge_VMContext *example=WasmEdge_VMCreate(NULL,NULL);
if(!example)return 1;

WasmEdge_String str1=WasmEdge_StringCreateByCString("lib");
res=WasmEdge_VMRegisterModuleFromFile(example,str1,"lib.wasm");
WasmEdge_StringDelete(str1);

if(!WasmEdge_ResultOK(res))return 1;

WasmEdge_VMLoadWasmFromFile(example,"calc.wasm");
WasmEdge_VMValidate(example);
WasmEdge_VMInstantiate(example);
WasmEdge_String addsq=WasmEdge_StringCreateByCString("add_and_square");
long long a,b;
WasmEdge_Value val[2],result[1];

while(1){
printf("Enter two numbers (a b): ");
   if(scanf("%lld %lld",&a,&b)!=2)break;
       val[0]=WasmEdge_ValueGenI64(a);
       val[1]=WasmEdge_ValueGenI64(b);
       res=WasmEdge_VMExecute(example,addsq,val,2,result,1);
    if(WasmEdge_ResultOK(res)){
        long long ans=WasmEdge_ValueGetI64(result[0]);
        printf("(%lld + %lld)^2 = %lld\n\n",a,b,ans);
        }else{
        printf("Error:%s\n",WasmEdge_ResultGetMessage(res));
        }
    }

WasmEdge_StringDelete(addsq);
WasmEdge_VMDelete(example);
return 0;
}