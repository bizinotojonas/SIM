async function atualizarUmidade()
{
    try
    {
        const response = await fetch("/humidity");
        const data = await response.json();

        document.getElementById("umidity").innerText =
        data.humidity + " %";
    }
    catch(error)
    {
        console.log("Erro ao obter umidade");
    }
}

async function regar()
{
    try
    {
        await fetch("/water", {
            method: "POST"
        });

        console.log("Pulso de irrigação enviado");
    }
    catch(error)
    {
        console.log("Erro ao enviar comando");
    }
}

// atualiza a cada 2 segundos
setInterval(atualizarUmidade, 2000);

// primeira leitura
atualizarUmidade();