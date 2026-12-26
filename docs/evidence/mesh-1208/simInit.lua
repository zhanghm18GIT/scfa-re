local originalBegin = BeginSession
function BeginSession()
    originalBegin()
    ForkThread(function()
        WaitTicks(20)
        local tests = {65536,65537,131072}
        local units = {}
        for i,count in tests do
            local x = 256-(i-2)*26
            local z = 256
            local u = CreateUnitHPR('uel0101',1,x,GetSurfaceHeight(x,z),z,0,0,0)
            table.insert(units,u)
        end
        WaitTicks(10)
        for i,count in tests do
            local name = '/units/meshcheck/ring'..tostring(count)..'_mesh'
            local u=units[i]
            u:SetMesh(name,true)
            LOG('MESH TEST '..name..' '..tostring(u:GetPosition()[2]))
        end
    end)
end
