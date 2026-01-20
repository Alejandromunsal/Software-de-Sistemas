#pragma once
namespace ss {

	class Dbg
	{
	private:	// Opcional, por defecto todo es privado
	public:
		Dbg();
		~Dbg();
		// Funciona exactamente igual que printf, pero envía la salida a la ventana de salida de depuración
		static int Print(char const* const formatString, ...);
		static bool SalidaDepuracion;
		static bool SalidaPantalla;
	};

} // Fin namespace