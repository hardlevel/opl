# Configuração do Repositório Privado - Open PS2 Loader (Modificado)

## Correções Implementadas

Este fork contém as seguintes correções para o Open PS2 Loader:

### 1. **Fix: Network Settings Travando**
- **Arquivo**: `src/ethsupport.c`
- **Problema**: NetBIOS ficava travado indefinidamente ao tentar resolver nomes
- **Solução**: Implementado `nbnsResolveWithTimeout()` com timeout de 30 segundos
- **Resultado**: Network settings não trava mais e mostra erro após timeout

### 2. **Fix: Textos Incorretos dos Menus**  
- **Arquivos**: `include/lang_autogen.h`, `src/lang_internal.c`
- **Problema**: Desalinhamento entre enum `_STR_IDS` e array `internalEnglish`
- **Solução**: Regenerados arquivos usando `lang_compiler.py` a partir do template YAML
- **Resultado**: Menus exibem textos corretos (ex: "Audio Settings" funciona corretamente)

## Passos para Criar Repositório Privado

### 1. Criar Novo Repositório no GitHub
1. Acesse [GitHub](https://github.com) e faça login
2. Clique em "New repository" (botão verde)
3. Configure:
   - **Repository name**: `Open-PS2-Loader-Fixed`
   - **Description**: `Open PS2 Loader com correções de rede e linguagem`
   - **Visibility**: ✅ Private (importante!)
   - **Initialize**: Deixe DESMARCADO (não inicializar com README)
4. Clique em "Create repository"

### 2. Configurar Remote do Seu Repositório
Execute os comandos abaixo no terminal, substituindo `SEU_USERNAME` pelo seu nome de usuário do GitHub:

```powershell
# Adicionar seu repositório como novo remote
git remote add private https://github.com/SEU_USERNAME/Open-PS2-Loader-Fixed.git

# Fazer push para seu repositório privado
git push private master

# (Opcional) Definir seu repo como upstream padrão
git remote set-url origin https://github.com/SEU_USERNAME/Open-PS2-Loader-Fixed.git
```

### 3. Verificar Upload
Após executar os comandos, verifique em seu GitHub se:
- ✅ Repositório está **Private**
- ✅ Commit está presente: "Fix: Resolver travamento network settings e textos incorretos dos menus"
- ✅ Arquivos modificados estão presentes

## Arquivos Principais Modificados

- `src/ethsupport.c` - Correção timeout NetBIOS
- `include/lang_autogen.h` - Enum de strings regenerado  
- `src/lang_internal.c` - Array de strings regenerado

## Compilação

Para compilar use o script:
```powershell
.\compile.bat
```

O arquivo `opl.elf` será gerado na raiz do projeto.

## Teste

Teste no PCSX2 ou PS2 real:
1. **Network Settings**: Não deve mais travar
2. **Menus**: Textos devem aparecer corretos (ex: "Audio Settings" abre a tela correta)

---
**Nota**: Este é um fork privado com correções específicas. Não suba para o repositório oficial sem aprovação dos mantenedores.